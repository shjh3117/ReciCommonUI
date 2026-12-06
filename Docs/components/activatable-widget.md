# ReciActivatableWidget

`UReciActivatableWidget`은 입력 장치가 바뀔 때도 화면 안의 유효한 포커스를 **오버라이드 없이** 유지하는 Screen·Dialog 기본 클래스입니다.

---

## 언제 사용하나요

- 모든 메뉴 **Screen**과 **Modal Dialog**의 부모 클래스로 사용합니다.
- `UCommonActivatableWidget`을 직접 상속할 때 발생하는 "장치 전환 시 포커스가 첫 위젯으로 튀는 문제"를 해결합니다.

---

## 기본 설정

1. Screen 또는 Dialog Blueprint의 **Class Settings > Parent Class**를 **`Reci Activatable Widget`**으로 설정합니다.
2. **Class Defaults > Interaction > Desired Focus Widget**에 첫 포커스 대상(예: `ReciList`나 `Cancel` 버튼)을 지정합니다.
3. `Get Desired Focus Target`은 **오버라이드하지 않습니다** (동적 타깃이 필요할 때만 오버라이드).
4. 시작 포커스가 `Desired Focus Widget`과 다른 화면은 `Construct`에서 직접 포커스를 부여합니다(예: `SetDrivenItemIndex(0, true)`).

---

## 동작 특징

- 화면(중첩 activatable 제외) 안의 보이고 enabled인 컨트롤이 이미 포커스를 쥐고 있으면, 장치 전환 시 그 `UWidget`을 반환해 포커스를 유지합니다.
- 이미 포커스된 위젯에 `UWidget::SetUserFocus`가 남기는 지연 포커스 요청을 장치 변경 직후 취소해, 같은 프레임의 마우스 클릭이 되돌아가는 현상을 방지합니다.
- `UEditableTextBox` 내부의 `SEditableText`처럼 별도 `UWidget`이 없는 복합 Slate 자식 편집 중에는 `None`을 반환해 편집 상태를 보호합니다.

---

## API

| 구분 | 이름 | 설명 |
| --- | --- | --- |
| **Property** | `Desired Focus Widget` | 초기 포커스를 받을 위젯 (`Class Defaults > Interaction`) |
| **Property** | `Is Back Handler` | Back 입력을 이 화면이 처리할지 여부 |
| **Property** | `Is Modal` | 모달 다이얼로그로 별도 Active Root 격리 여부 |

---

## 코드 & 데모

- **소스**: [`ReciActivatableWidget.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Widgets/ReciActivatableWidget.h) · [`ReciActivatableWidget.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Widgets/ReciActivatableWidget.cpp) · [`ReciFocusUtils.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Focus/ReciFocusUtils.cpp)
- **테스트**: [`ReciDeviceChangeTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciDeviceChangeTest.cpp)
- **데모**: `WBP_DemoScreen`, `WBP_DemoConfirmModal`
