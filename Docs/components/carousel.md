# ReciCarouselScrollBox

`UReciCarouselScrollBox` *(선택 모듈 `ReciCommonUIWidgets`)* 는 선택된 항목을 뷰포트 중앙으로 부드럽게 정렬하는 **루핑·비루핑 캐러셀**입니다.

---

## 핵심 기능

- **중앙 정렬 & 스냅**: 프레임 독립 `Center Motion`으로 선택 항목을 중앙에 놓으며, 드래그 후 `Snap To Closest Item` / `Snap Delay`로 가장 가까운 카드에 안착합니다.
- **루핑 / 비루핑 런타임 전환**: 하위 `ReciList`의 `Looping Entries`가 켜져 있으면 무한 루핑, 끄면 끝 패딩으로 처음·끝 아이템을 중앙에 세웁니다(`SetLoopingEntries`로 런타임 전환 가능).
- **명확한 클릭 규칙**: 옆 카드를 클릭하면 중앙 정렬 + 선택만 수행하고, **중앙 카드를 클릭하거나 Accept할 때만 Confirm**합니다.
- **강조 프로토콜 (`IReciListEntryEmphasis`)**: 중앙과의 거리(`Presentation Blend Distance`)에 따라 각 엔트리에 `0.0 ~ 1.0` 강조값을 전달해 스케일·투명도 효과를 구동합니다.

---

## 조립 방법

```text
ReciCarouselScrollBox
 └── ReciHorizontalBox (또는 ReciVerticalBox — 유일한 자식)
      └── ReciList 또는 ReciAdvancedList (Looping Entries ✓)
```

---

## API

| 구분 | 멤버 |
| --- | --- |
| **Properties** | `Snap To Closest Item`, `Snap Delay`, `Center Motion`, `Presentation Blend Distance` |
| **Functions** | `SetCenteredItemIndex`, `GetCenteredItem`, `GetCenteredItemIndex` |
| **Events** | `OnCenteredItemChanged` |

---

## 코드 & 데모

- **소스**: [`ReciCarouselScrollBox.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Public/Widgets/ReciCarouselScrollBox.h) · [`ReciCarouselScrollBox.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Private/Widgets/ReciCarouselScrollBox.cpp)
- **테스트**: [`ReciCarouselTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Private/Tests/ReciCarouselTest.cpp) · [`ReciDemoCarouselPageTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Private/Tests/ReciDemoCarouselPageTest.cpp)
- **데모**: **Carousel** (`WBP_DemoCarouselPage`, `W_DemoCard`)
