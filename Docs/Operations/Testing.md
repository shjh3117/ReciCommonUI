# 테스트 및 품질 검증 가이드 (Testing & QA)

> **문서 체계**: [Docs 허브](../README.md) · [구현 스펙](../Reference/SPEC.ko.md) · [설계 허브](../Architecture/DESIGN.md) · **테스트 (`Testing.md`)** · [트러블슈팅](Troubleshooting.md)

이 문서는 Reci Common UI의 **빌드, 102개 자동화 테스트 실행 방법, 테스트 카탈로그, 그리고 자동화로 커버되지 않는 수동 QA 체크리스트**를 정리합니다.

---

## 검증 계층

| 계층 | 도구 / 하네스 | 검증 대상 | 실행 시점 |
| --- | --- | --- | --- |
| **1. 단위·통합 자동화 (97개)** | Unreal Automation Test (`FReciTestHarness`, `SVirtualWindow`, User Index 7 격리) | 포커스, 입력 우선순위, 스틱 주축, 리스트 rebuild/복원, 드롭다운, 키 힌트, 내비게이션, 모션, 캐러셀, Two-Level, 경고 보고 | 코드 변경마다 |
| **2. 데모 에셋 통합 (5개)** | 실제 데모 Widget Blueprint(`WBP_DemoScreen`, `WBP_DemoConfirmModal`, 5개 페이지) | BP 컴파일 무결성, Composer → Screen → ModalStack 흐름, 힌트 숨김/공간 유지, 탭 인터랙션 | 코드/에셋 변경마다 |
| **3. PIE 수동 QA** | `/ReciCommonUI/Demo/DemoMap` (키보드·게임패드·마우스·터치) | **Slate hit-test 기반 포인터/휠 라우팅**, 실시간 장치 전환, 시각적 스타일·모션 체감 | 마일스톤 / 릴리스 전 |

---

## 자동화 테스트 실행

### 1. 에디터 빌드 (Windows PowerShell)

```powershell
& 'C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat' `
  ReciCommonUIDemoEditor Win64 Development `
  'c:\Users\jhn71\ReciCommonUIDemo\ReciCommonUIDemo.uproject' -WaitMutex -NoHotReload
```

### 2. 전체 테스트 실행 (102개)

```powershell
& 'C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe' `
  'c:\Users\jhn71\ReciCommonUIDemo\ReciCommonUIDemo.uproject' `
  -ExecCmds="Automation RunTests ReciCommonUI; Quit" `
  -unattended -nop4 -nosplash -NullRHI -stdout -FullStdOutLogOutput
```

- **통과 기준**: 종료 코드 `0` (`**** TEST COMPLETE. EXIT CODE: 0 ****`), 실패 `0건`, `LogBlueprint: Error:` `0건`.

### 3. 도메인별 부분 실행

```powershell
# 포커스 및 입력 라우팅만 빠르게 확인
-ExecCmds="Automation RunTests ReciCommonUI.Focus+ReciCommonUI.Input; Quit"

# 데모 Blueprint 통합 테스트만 확인
-ExecCmds="Automation RunTests ReciCommonUI.Demo; Quit"
```

---

## 자동화 테스트 카탈로그 (총 102개)

| 도메인 | 개수 | 주요 검증 범위 (`ReciCommonUI.*`) |
| --- | ---: | --- |
| **List** | 17 | Emphasis, Controller, EntrySupport, FocusReturn, NavigationInput/Drag, RebuildFocus(Return/Fallback), Hold/Entry/Looping/HostedLayout 경고, ItemsBoxBinding, TextItems, LoopingEntries, SetLoopingEntries |
| **Input** | 15 | DeviceChangePress, EventTimeResolver, FocusedListRouting, PopupBackFirst, IsKeyMappedToAction, Routing(RawInput.TextField/KeySelector, NestedScreens, Modality, InputMode, PopupLayer, Repeats, Sticks, StickDominantAxis) |
| **Motion** | 10 | ScaleSetting 및 프레임 독립 보간·관성 감쇠 수식 |
| **Navigation** | 8 | Config(AddsMappedKeys, ReplacesDefaultKeys, IgnoresPointerKeys, TabOff, StickDominantAxis), InputData, Subsystem(OptIn, InstallsConfig) |
| **KeyText** | 7 | Glyphs, Names, Filter, Devices, Routing, Layout, Style |
| **ScreenInput** | 7 | ActionsFromInputMapping, Actions, IgnoredSetup/RegisterWithoutInterface/UnregisteredScreen 보고, Reachability, Suspended |
| **Carousel** | 6 | Centring, NavigationInputDrag, NavigationRules, LoopRebuildFocus, RebuildFocusCentring, DragFocusReturn |
| **Interaction** | 6 | Coordinator.InstallOnDemand, Contract, DefaultListRole, KeyCursor, AdvancedListContract/FocusReturn |
| **Demo** | 5 | CarouselPage, GridPage, ListPage, ModalPage, TwoLevelPage |
| **Dropdown** | 5 | PopupBinding, ToggleSettings, Options, Popup, AnchorToggle |
| **TwoLevelList** | 5 | 기본 동작, PlacementCompileChecks, OverridesReported, RebuildFocus, FocusReturn |
| **KeyHint** | 4 | Rule, ActiveRoot, FocusWidth, RoutingStages |
| **ScrollBox** | 2 | MotionScale, RebuildIntoView |
| **Focus** | 1 | `Focus.ActivatableWidget` — `DesiredFocusWidget`, `ReciList` 진입, `UCommonButtonBase` 포커스 유지, `UNamedSlot`, `UEditableTextBox` 보호, 중첩 activatable, 지연 포커스 요청 취소 |
| **FocusStyleButton** | 1 | `DisplayScaleWrapper` (`MaxDisplayScale > 1`) |
| **Layout** | 1 | `TileNavigation` |
| **Text** | 1 | `MaxLines` |
| **TestHarness** | 1 | `SetUpAndTearDown` (User 7 격리·복원) |

---

## 수동 QA 매트릭스 (PIE)

> [!IMPORTANT]
> Slate가 `SVirtualWindow`를 hit-test하지 않으므로 **포인터·휠 히트테스트 영역**은 자동화 테스트가 없습니다([DESIGN.md, Known deviations](../Architecture/DESIGN.md#known-deviations)). 릴리스 전 `/ReciCommonUI/Demo/DemoMap`에서 아래 항목을 확인합니다.

### 장치 전환 & 엣지 케이스

| ID | 시나리오 | 기대 결과 |
| --- | --- | --- |
| **QA-01** | 키보드로 Lists 탭 3번째 엔트리 포커스 → 게임패드 D-Pad 입력 | 포커스가 탭(`Pages`)으로 튀지 않고 3번째 엔트리에서 바로 이동. 힌트가 게임패드 키로 전환 |
| **QA-02** | 게임패드 포커스 → 마우스 커서 이동 | 기존 포커스 유지, 마우스 위 항목은 hover만 표시(외곽선 없음, 값 불변) |
| **QA-03** | 게임패드 포커스 → 마우스로 다른 버튼 클릭 | 클릭한 버튼으로 포커스 정상 이동, 이전 엔트리로 되돌아가지 않음 |
| **QA-04** | 포커스가 화면 밖인 상태에서 게임패드 A(Accept) 입력 | 첫 입력이 초기 target에 포커스만 부여, 즉시 Confirm하지 않음 |
| **QA-05** | `Editor Preferences > Play > Use Mouse for Touch` 켜기 | key-binding row 외 모든 힌트 숨김, 위젯 레이아웃 위치 불변 |
| **QA-06** | 게임패드 스틱 대각선 입력 (`Stick Dominant Axis ✓`) | 한 번에 더 많이 민 축 1방향으로만 이동 |

### 포인터 · 휠 히트테스트 (수동 전용)

| ID | 시나리오 | 기대 결과 |
| --- | --- | --- |
| **QA-P1** | 리스트 위 호버 후 리스트 밖으로 이동 | 호버/이탈만으로 포커스를 가져가지 않음 |
| **QA-P2** | 엔트리 위에서 `Drag Trigger Distance` 이상 교차축 드래그 후 release | 클릭 취소, 교차축 `On Navigation Input` 1회만 발생 |
| **QA-P3** | 스크롤 축 방향 드래그 후 release | 클릭 취소, 관성 glide 자연스럽게 진행 |
| **QA-P4** | 리스트 위 마우스 휠 회전 | 포커스를 뺏지 않고 스크롤(또는 `Navigate With Mouse Wheel` 시 항목 이동) |
| **QA-P5** | 드롭다운 열린 상태에서 바깥 리스트 호버/휠/클릭, 앵커 클릭 | 아래 리스트가 포인터·휠 가로채지 못함; 앵커 press로 닫히고 release에서 재오픈 안 됨 |

### 데모 6개 탭 빠른 확인

- **Lists**: Up/Down 이동, Left/Right·−/+·좌우 드래그 값 변경, `Reset`(`R`/Y) 후 기존 엔트리 포커스 유지
- **Choices**: 텍스트/Enum 드롭다운 열기·이동·선택·Back 취소(값·포커스 복원), 키-바인딩 행 장치별 고정 힌트
- **Carousel**: 루핑 이동, 옆 카드 클릭 시 중앙 정렬(미확정), 중앙 카드 클릭/Accept 확정, 선택 카드 스케일 확대
- **Grid**: Tile Box 2D 이동, Accept/클릭으로 Multi 토글
- **Modal**: `Cancel` 초기 포커스 → `OK` 이동 → 마우스 이동해도 `OK` 유지 → Back(`Backspace`/B) 또는 `OK` 닫기 → 결과 갱신·포커스 복원, 열린 동안 아래 힌트 숨김
- **Two-Level**: 부모 축 이동, 자식 축 캐러셀 선택, Confirm 시 `(부모, 자식)` 쌍 표시
