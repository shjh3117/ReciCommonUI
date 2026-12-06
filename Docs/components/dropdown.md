# ReciDropdown

`UReciDropdownBase`와 `UReciDropdownPopup`은 최상위 팝업 레이어 위에서 동작하는 **드롭다운 선택 컴포넌트**입니다. 텍스트 배열이나 Unreal Enum으로 옵션을 채우며, 4종 디바이스 모두 일관된 열기·선택·취소·포커스 복원을 제공합니다.

---

## 핵심 기능

- **텍스트 & Enum 지원**: `SetDropdownOptions` 또는 `SetDropdownEnum`으로 즉시 옵션을 구성합니다.
- **최상위 팝업 레이어**: 열린 동안 Back 키로 1단 닫기(기존 값 유지)를 처리하며, 아래 Screen 입력과 아래 리스트의 포인터·휠을 차단합니다.
- **포커스 자동 복원**: 옵션 안에서 닫히면 ① 열기 직전 포커스를 쥐고 있던 위젯(예: 드롭다운을 품은 리스트 행) → ② 드롭다운 버튼 자체 → ③ 그대로 유지 순으로 복원합니다.
- **토글 계약 검증**: `Click Method = Mouse Down`, `Is Selectable`, `Is Toggleable`, `Interactable When Selected` 4개 설정과 팝업 `Options` 배치를 컴파일·런타임 시 자동 검사합니다.

---

## ReciDropdownPopup

팝업 Blueprint는 `UReciDropdownPopup`을 상속하고, Reci 레이아웃 박스 안에 이름이 정확히 **`Options`**인 `ReciList`를 배치합니다.

```text
ReciDropdownPopup
 └── ReciVerticalBox (또는 ReciHorizontalBox)
      └── Options (ReciList, BindWidget)
```

---

## API

| 구분 | 멤버 |
| --- | --- |
| **Properties** | `Dropdown Popup Class`, `Dropdown Entry Widget Class` |
| **Functions** | `SetDropdownOptions`, `SetDropdownEnum`, `SetSelectedIndex`, `OpenDropdown`, `CloseDropdown`, `ToggleDropdown` |
| **Events** | `OnSelectionChanged` *(새 값일 때만)*, `OnDropdownOpenChanged` *(열림·닫힘 매번)* |

---

## 코드 & 데모

- **소스**: [`ReciDropdownBase.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Widgets/ReciDropdownBase.h) · [`ReciDropdownPopup.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Widgets/ReciDropdownPopup.h) · [`ReciTextListItemButtonBase.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Widgets/ReciTextListItemButtonBase.h)
- **테스트**: [`ReciDropdownTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciDropdownTest.cpp)
- **데모**: **Choices** (`WBP_DemoChoicesPage`, `W_DemoDropdown`, `W_DemoDropdownPopup`)
