# 빌드 · 테스트 · 트러블슈팅 (Operations)

> 설계 규칙은 [DESIGN.md](DESIGN.md), 조립·API 사전은 [SPEC.ko.md](SPEC.ko.md)를 참고하세요.

개발 중 바로 실행하는 **빌드·자동화 테스트 커맨드, PIE 수동 QA, 증상별 트러블슈팅, UE 업그레이드 점검 포인트**를 한 장에 모은 문서입니다.

---

## 1. 빌드 & 자동화 테스트 실행

### 에디터 빌드 (Windows PowerShell)

```powershell
& 'C:\Program Files\Epic Games\UE_5.8\Engine\Build\BatchFiles\Build.bat' `
  ReciCommonUIDemoEditor Win64 Development `
  'c:\Users\jhn71\ReciCommonUIDemo\ReciCommonUIDemo.uproject' -WaitMutex -NoHotReload
```

### 전체 자동화 테스트 실행 (102개, `FReciTestHarness` User 7 격리)

```powershell
& 'C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe' `
  'c:\Users\jhn71\ReciCommonUIDemo\ReciCommonUIDemo.uproject' `
  -ExecCmds="Automation RunTests ReciCommonUI; Quit" `
  -unattended -nop4 -nosplash -NullRHI -stdout -FullStdOutLogOutput
```

- **통과 기준**: `EXIT CODE: 0`, 실패 `0건`, `LogBlueprint: Error:` `0건`.
- **부분 실행 예시**: `ReciCommonUI.Focus+ReciCommonUI.Input`, `ReciCommonUI.Demo`, `ReciCommonUI.List`.

---

## 2. 수동 QA (PIE)

> Slate가 `SVirtualWindow`를 hit-test하지 않으므로 **포인터·휠 라우팅**은 자동화 테스트가 없습니다([DESIGN.md, Known deviations](DESIGN.md#known-deviations)). 릴리스 전 `/ReciCommonUI/Demo/DemoMap`에서 4종 디바이스로 확인합니다.

- **장치 전환**: 키보드/패드 포커스 중 마우스 이동해도 포커스 유지(hover만 표시) · 마우스 클릭 시 새 버튼으로 이동 · 포커스 없는 상태에서 첫 Accept는 포커스만 부여(즉시 실행 X)
- **터치 (`Editor Preferences > Play > Use Mouse for Touch`)**: key-binding row 외 힌트 숨김 + 레이아웃 위치 고정
- **스틱**: 대각선 입력 시 `Stick Dominant Axis` 1축 이동
- **포인터·휠 (수동 전용)**: 리스트 hover/이탈/휠이 포커스를 뺏지 않음 · 교차축 drag 시 클릭 취소 및 `On Navigation Input` 1회 · 축 방향 drag 시 클릭 취소 및 관성 scroll · 드롭다운 열린 동안 바깥 리스트 차단 및 앵커 클릭 시 닫기(재오픈 X)
- **데모 6개 탭**: Lists(−/+·드래그·Reset 후 포커스 유지) · Choices(드롭다운 확정/Back 취소·고정 힌트) · Carousel(옆 카드 중앙 정렬·중앙 카드 확정) · Grid(Multi 토글) · Modal(`Cancel` 초기 포커스·`OK` 유지·아래 힌트 숨김) · Two-Level(직교 이동·Confirm 쌍 표시)

---

## 3. 증상별 트러블슈팅 & 진단 로그

| 증상 | 원인 | 해결 |
| --- | --- | --- |
| 게임패드 A(Accept)가 첫 입력에서 무시됨 | `CommonUI.ShouldVirtualAcceptSimulateMouseButton=1` | `Config/DefaultEngine.ini` `[ConsoleVariables]`에 `=0` 추가 후 에디터 재시작 |
| 장치 전환 시 포커스가 첫 항목/탭으로 튐 | Screen/Dialog가 `CommonActivatableWidget` 직접 상속 | **`Reci Activatable Widget`**으로 Reparent 후 `Desired Focus Widget` 지정 |
| 포커스 외곽선 위에 점선/흰 사각형 이중 표시 | Slate 기본 포커스 사각형 활성 | `Project Settings > User Interface > Focus > Render Focus Rule = Never` |
| PIE에서 `Escape`가 Back 대신 PIE를 종료함 | PIE Stop 단축키가 `Escape` 선점 | Back에 `Escape`+`Backspace` 함께 매핑, PIE 테스트는 `Backspace`/패드 `B` |
| 키 힌트가 안 보이거나 일부 키가 빠짐 | Enhanced Input 미활성 · 모달 아래 · 캡처/팝업/Screen Action 선점 · `Use Mouse for Touch` 켜짐 | `LogReciCommonUI` 확인 → active root·suspend·터치 시뮬레이션 점검 |
| `Set List Items` 후 포커스·스크롤 초기화 | 매번 `NewObject`로 새 인스턴스 생성 | 기존 `UObject` 수정 후 재전달(또는 ID 기준 재매핑) |

### 주요 `LogReciCommonUI` 경고 요약
Reci는 잘못된 설정을 Shipping 크래시 없이 컴파일 경고 또는 `LogReciCommonUI` 1회 보고로 알립니다.
- **Input / Screen**: `EnhancedInputSupportOff`, `InputDataClassNotFound`, `RegisterScreenInput`, `UnregisteredScreen`, `IgnoredScreenInputSetup`
- **List / Hint / Dropdown**: `ActivatableEntry`, `HoldEntry`, `ItemsBox`, `HostedItemsBoxLayout`, `LoopingTile`/`LoopingOutsideViewport`, `HintHideWhenUnmapped`, `Dropdown*`
- **Motion / Two-Level**: `MotionScaleRejected`, `TwoLevel*`(바인딩·동일 축·Tile Box·override 경고)

---

## 4. 마이그레이션 & UE 업그레이드 점검

### `KeepFocusOrTarget` → `UReciActivatableWidget`
1. Screen/Dialog 부모 클래스를 `Reci Activatable Widget`으로 Reparent.
2. `Get Desired Focus Target` 오버라이드 제거(동적 target이 필요할 때만 유지하고 `KeepFocusOrTarget` 노드만 제거).
3. `Class Defaults > Interaction > Desired Focus Widget` 지정 후 컴파일 오류 0건 확인.

### UE 엔진 업그레이드 점검 5대 접점 (UE 5.8 기준)
1. `FActivatableTreeRoot::HandleInputMethodChanged` / `FocusLeafmostNode()` (`UIActionRouterTypes.cpp`)
2. `UWidget::SetUserFocus()`의 `DelayedSlateOperations.SetUserFocus` 동작 (`Widget.cpp`)
3. `UCommonButtonInternalBase::RebuildWidget()` 내부 `SCommonButton` 부모 계층 (`ReciFocusUtils::FindFocusedWidget`)
4. `FCommonInputPreprocessor`의 `PreGame` 버킷 위치 (`FReciFocusSnapshotProcessor`와 `FReciInputFocusProcessor` 사이)
5. `UCommonInputSubsystem::OnInputMethodChanged` 프로퍼티명 및 브로드캐스트 순서
