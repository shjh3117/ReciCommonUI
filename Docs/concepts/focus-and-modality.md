# Focus & Modality

키보드, 게임패드, 마우스, 터치를 오가며 조작할 때 포커스가 튀거나 모달 아래 화면이 오작동하지 않도록 보장하는 규칙입니다.

---

## 상태 분리 원칙

Reci Common UI는 수명이 다른 6가지 상태를 엄격히 분리합니다.

| 상태 | 의미 | 수명 |
| --- | --- | --- |
| **Hover** | 포인터가 올라간 요소 | 포인터 이탈까지 (기본으로 focus·selection 불변) |
| **Focus** | 유저별 Slate 입력 수신자 | 레이어 닫힘 시 복원, 키 조작 중 항상 표시 |
| **Driven Item** | 리스트의 내비게이션 커서 | 포커스가 떠나도 유지 (`Show Driven Item Cursor`로 키 커서 표시 가능) |
| **Selected / Value** | 저장된 선택값 | focus·hover와 독립 (`Single` 1개, `Multi` 복수) |
| **Pressed** | 누름 피드백 | release·취소·capture loss까지 |
| **Confirm** | 상태가 아닌 1회 이벤트 | 물리적 활성화 1회에 핸들러 1회 |

---

## 장치 전환 시 포커스 유지 (`ReciActivatableWidget`)

CommonUI는 입력 장치가 바뀔 때마다(예: 게임패드 조작 중 마우스를 살짝 움직일 때) 활성 화면의 `GetDesiredFocusTarget()`을 다시 호출합니다.

Screen과 Dialog가 **`ReciActivatableWidget`**을 상속하고 `Desired Focus Widget`을 지정하면 별도 오버라이드 없이 다음이 자동으로 보장됩니다.

1. **현재 포커스 보존**: 화면 안(중첩 activatable 제외)의 보이고 enabled인 컨트롤이 이미 포커스를 쥐고 있으면 그 `UWidget`을 반환해 포커스를 그 자리에 둡니다.
2. **같은 프레임 클릭 보호**: 이미 포커스된 위젯에 대한 `UWidget::SetUserFocus` 지연 요청을 입력 장치 변경 직후 취소해, 마우스로 다른 버튼을 클릭한 같은 프레임에 포커스가 되돌아가는 현상을 막습니다.
3. **복합 편집 위젯 보호**: `UEditableTextBox` 내부의 `SEditableText`처럼 별도 `UWidget`이 없는 복합 Slate 자식이 포커스를 쥐고 있으면 `None`을 반환해 편집 상태를 유지합니다.
4. **비가시 타깃 오작동 방지**: 장치 전환으로 포커스가 새로 이동한 첫 키 입력은 포커스만 주고 즉시 Confirm하지 않습니다.

---

## Modal Dialog & Popup Layer

### Modal Dialog (`ModalStack` / `Is Modal`)
- 다이얼로그는 `ReciActivatableWidget`에서 `Is Modal` ✓, `Is Back Handler` ✓를 켜고 Composer의 `ModalStack`에 push합니다.
- CommonUI가 `Is Modal` 위젯을 별도 Active Root로 격리하므로, 열린 동안 아래 Screen은 입력을 받지 않고 키 힌트도 자동으로 숨겨집니다.

### Popup Layer (`ReciDropdownPopup`)
- 드롭다운 같은 non-activatable 팝업은 Reci 코디네이터의 최상위 팝업 레이어로 등록됩니다.
- Back은 팝업을 한 번에 한 레이어씩 닫고, 열린 동안 아래 Screen의 입력과 아래 리스트의 포인터·휠을 차단합니다.
- 닫히면 팝업을 열기 직전 포커스를 쥐고 있던 위젯으로 포커스를 복원합니다.

### 모든 다이얼로그 아래에서도 동작하는 키
볼륨 조절처럼 모달이 열려 있어도 항상 동작해야 하는 키는 CommonUI의 Persistent Binding(`Is Persistent Binding` 또는 `bIsPersistent`)을 사용합니다.

---

## 관련 코드
- [`ReciActivatableWidget.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Widgets/ReciActivatableWidget.h) · [`.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Widgets/ReciActivatableWidget.cpp)
- [`ReciFocusUtils.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Focus/ReciFocusUtils.h) · [`.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Focus/ReciFocusUtils.cpp)
