# 트러블슈팅 · 진단 로그 · 마이그레이션

> **문서 체계**: [Docs 허브](../README.md) · [구현 스펙](../Reference/SPEC.ko.md) · [설계 허브](../Architecture/DESIGN.md) · [테스트](Testing.md) · **트러블슈팅 (`Troubleshooting.md`)**

이 문서는 **`LogReciCommonUI` 경고 토픽 레퍼런스, 증상별 해결 런북, 버전 마이그레이션 절차**를 정리합니다.

---

## 증상별 트러블슈팅 런북

| 증상 | 주요 원인 | 해결 방법 |
| --- | --- | --- |
| **게임패드 A(Accept)가 첫 입력에서 무시되거나 엉뚱한 버튼을 누름** | `CommonUI.ShouldVirtualAcceptSimulateMouseButton`이 `1`(기본값)로 켜져 있음 | `Config/DefaultEngine.ini` `[ConsoleVariables]`에 `CommonUI.ShouldVirtualAcceptSimulateMouseButton=0` 추가 후 에디터 재시작 |
| **장치 전환(마우스 이동·패드 입력) 시 포커스가 첫 항목/탭으로 튐** | Screen/Dialog가 `CommonActivatableWidget`을 직접 상속함 | 부모를 **`Reci Activatable Widget`**(`UReciActivatableWidget`)으로 Reparent하고 `Desired Focus Widget`만 설정 |
| **포커스 외곽선 위에 흰색/점선 사각형이 이중으로 그려짐** | Slate 기본 포커스 사각형 활성 | `Project Settings > User Interface > Focus > Render Focus Rule = Never` |
| **PIE에서 `Escape`로 Back이 안 먹고 PIE가 종료됨** | PIE Stop 단축키가 `Escape` 선점 | Back 액션에 `Escape`와 **`Backspace`**를 함께 매핑하고 PIE에서는 `Backspace`/게임패드 `B`로 테스트 |
| **키 힌트가 안 보이거나 특정 키가 빠져 있음** | ① `Enable Enhanced Input Support` 꺼짐 ② 모달이 active root 가림 ③ 키 캡처/열린 팝업/앞선 Screen Action이 선점 ④ `Use Mouse for Touch` 켜짐 | `LogReciCommonUI` 확인 → active root·Screen Action suspend 상태·`Use Mouse for Touch` 점검 |
| **`Set List Items` 후 포커스/스크롤이 초기화됨** | 아이템 `UObject`를 매번 `NewObject`로 새로 생성해 identity 변경 | 기존 `UObject` 인스턴스를 수정해 재전달하거나, 새 객체 생성 시 게임에서 ID 기준으로 선택/driven index 재매핑 |
| **WASD 등 커스텀 내비게이션 키가 안 먹고 화살표만 먹힘** | `Reci UI Input Data` 미지정 또는 `IMC` 미추가 | Project Settings의 `Input Data` 확인 + Composer `Construct`에서 `Add Mapping Context` 호출 확인 |

---

## `LogReciCommonUI` 진단표

Reci는 처리 불가 구성을 **Blueprint 컴파일 경고** 또는 **`LogReciCommonUI` 1회 보고**(`ReciReport.h`)로 알립니다. 로그에 아래 토픽이 보이면 모두 수정합니다.

| 심각도 | 토픽 | 원인 | 조치 |
| --- | --- | --- | --- |
| **Warning** | `EnhancedInputSupportOff` | `Reci UI Input Data` 지정했으나 CommonUI `Enable Enhanced Input Support` 꺼짐 | Common Input Settings에서 **Enable Enhanced Input Support** 켜기 |
| **Warning** | `InputDataClassNotFound` | Common Input Settings의 Input Data 클래스 로드 실패 | Input Data 에셋 경로 확인 및 재지정 |
| **Warning** | `RegisterScreenInput` | `nullptr` 또는 `IReciScreenInput` 미구현 위젯으로 `RegisterScreenInput` 호출 | Screen에 **Reci Screen Input** 인터페이스 구현 후 `self` 전달 |
| **Warning** | `UnregisteredScreen` | `IReciScreenInput` 구현했으나 Activate 다음 틱까지 `RegisterScreenInput` 미호출 | `On Activated`에서 `Register Screen Input(self)`, `On Deactivated`에서 `Unregister Screen Input(self)` |
| **Warning** | `IgnoredScreenInputSetup` | Screen Input Mapping에 Trigger 또는 Modifier 설정됨 | 해당 액션에서 Trigger/Modifier 제거하거나 stock Enhanced Input 사용 |
| **Warning** | `ActivatableEntry` | `Entry Widget Class`가 `CommonActivatableWidget` 파생 | 엔트리 부모를 `ReciFocusStyleButtonBase` 또는 `UserWidget`으로 변경 |
| **Warning** | `HoldEntry` | 리스트 엔트리에 CommonUI Hold 설정됨 | 엔트리의 Hold 요구 옵션 해제 |
| **Error** | `ItemsBox` | 커스텀 네이티브 `UReciList`가 `ItemsBox`(`UReciListPanel`) 미바인딩 | `WidgetTree`에 `ItemsBox` 이름의 `UReciListPanel` 배치 |
| **Warning** | `HostedItemsBoxLayout` | `Reci List` 자체 `ItemsBox` 설정이 상위 Reci layout box에 의해 대체됨 | 간격·래핑은 상위 `Reci Vertical/Horizontal/Tile Box`에서 설정 |
| **Warning** | `LoopingTile` / `LoopingOutsideViewport` | `Looping Entries`를 Tile Box 또는 비루핑 뷰포트 밖에 설정 | `Reci Carousel Scroll Box` 하위 Vertical/Horizontal Box에서만 사용 |
| **Warning** | `HintHideWhenUnmapped` | 버튼 `InputActionWidget`의 `Hide When Unmapped` 꺼짐 | `Hide When Unmapped ✓` 유지 |
| **Warning / Error** | `DropdownToggleSettings` / `DropdownPopupClass` / `DropdownOptions` / `DropdownWithoutOptions` / `DropdownAnchor` | 드롭다운 토글 설정 변경, 팝업 클래스 누락, `Options`가 레이아웃 박스 밖, 앵커 오류 | 기본 토글 설정 유지, `Reci Dropdown Popup` 지정, `Options`를 Reci 레이아웃 박스 안에 배치 |
| **Warning** | `MotionScaleRejected` / `DefaultMotionScaleOutOfRange` | `MotionScale`이 `[0.0, 1.0]` 범위 초과 또는 NaN/Inf | `0.0 ~ 1.0` 범위 유한값 전달 |
| **Error** | `TwoLevelParentList` / `TwoLevelChildList` / `TwoLevelSameAxis` / `TwoLevelPlacement` / `TwoLevelEntryClass` / `TwoLevelParentEntries` / `TwoLevelChildEntries` / `TwoLevelChildButton` | Two-Level 바인딩 누락, 동일 축 또는 Tile Box 사용, 잘못된 엔트리 클래스 | 부모·자식 박스를 직교 축으로 배치, 부모 행 `ReciTwoLevelItemBase`, 자식 `ReciTwoLevelEntry` 구현 (`Is Configuration Valid`로 확인) |
| **Warning** | `TwoLevelDroppedSetting` / `TwoLevelHoverChanged` | Two-Level 바인딩 중 override/무시 속성이 기본값과 다르거나 바인딩 중 `Allow Pointer Hover` 변경 | 해당 속성은 `ReciTwoLevelListBase` 측에서 설정 |

---

## 마이그레이션 가이드

### `KeepFocusOrTarget` → `UReciActivatableWidget`

기존에 `CommonActivatableWidget` + `KeepFocusOrTarget`을 쓰던 Screen/Dialog 전환 절차:

1. Screen/Dialog Blueprint의 **Class Settings > Parent Class**를 **`Reci Activatable Widget`**으로 Reparent.
2. **My Blueprint > Functions**에서 `Get Desired Focus Target` 오버라이드 삭제(동적 target이 필요하면 `KeepFocusOrTarget` 노드만 제거하고 target 위젯을 직접 반환).
3. **Class Defaults > Interaction > Desired Focus Widget**에 초기 포커스 위젯(예: `Items`, `Pages`, `Cancel`) 지정.
4. Blueprint 컴파일 후 `LogBlueprint` 오류 0건 확인.
