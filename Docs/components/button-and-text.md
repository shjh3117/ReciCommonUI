# Button & Text Block

## ReciFocusStyleButtonBase

`UReciFocusStyleButtonBase`는 Reci Common UI의 **모든 버튼과 리스트 엔트리의 기본 클래스**입니다. CommonUI Style slot(`Hovered` + 포커스 외곽선)을 재사용해 별도 Focused 스타일 없이도 일관된 포커스·키 커서를 표현합니다.

### 핵심 기능
- **포커스 · 키 커서 스타일**: 키 조작 중 포커스와 `SetKeyCursorVisual`에 동일한 포커스 외곽선을 적용합니다(마우스 호버는 외곽선 비표시).
- **자동 키 힌트 구동**: 트리에 이름이 정확히 **`InputActionWidget`**인 `ReciMappedKeyText`를 두면 `Triggering Enhanced Input Action` → `Hint Input Action` → 포커스 시 Click 액션 순으로 키를 자동 표시합니다.
- **Bound Action Bar 연동**: `Show Triggering Action In Action Bar`를 켜면 버튼의 단축키가 Action Bar에 자동 등록됩니다.
- **디스플레이 스케일 래퍼**: `Max Display Scale > 1.0`으로 설정하면 선택 카드 확대(`SetDisplayScale`) 시 레이아웃 크기를 안전하게 확보합니다.

### API (`UReciFocusStyleButtonBase`)

| 구분 | 멤버 |
| --- | --- |
| **Properties** | `Style`, `Focus On Hover`, `Hint Input Action`, `Show Triggering Action In Action Bar`, `Max Display Scale`, *(CommonUI `Triggering Enhanced Input Action`)* |
| **Functions** | `SetKeyCursorVisual(bool)`, `SetDisplayScale(float)` |

---

## ReciTextBlock

`UReciTextBlock`은 최대 표시 줄 수를 제한할 수 있는 `UCommonTextBlock` 확장 위젯입니다.

| 구분 | 멤버 | 설명 |
| --- | --- | --- |
| **Property** | `Max Lines` | 표시할 최대 줄 수 (`0`이면 무제한) |

---

## 코드 & 데모

- **소스**: [`ReciFocusStyleButtonBase.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Widgets/ReciFocusStyleButtonBase.h) · [`ReciFocusStyleButtonBase.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Widgets/ReciFocusStyleButtonBase.cpp) · [`ReciTextBlock.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Widgets/ReciTextBlock.h)
- **테스트**: [`ReciFocusStyleButtonTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciFocusStyleButtonTest.cpp) · [`ReciTextBlockTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciTextBlockTest.cpp)
- **데모**: `W_DemoButton`, `W_DemoActionButton`, `W_DemoEntry`
