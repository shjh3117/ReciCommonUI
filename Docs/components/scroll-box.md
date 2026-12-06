# ReciScrollBox

`UReciScrollBox`는 `ReciList`의 레이아웃 박스를 감싸는 **프레임 레이트 독립 스크롤 뷰포트**입니다.

---

## 핵심 기능

- **프레임 독립 모션 (`ReciMotion`)**: 30fps와 144fps에서 동일한 스크롤 보간과 관성 glide 거리를 유지하며, 플레이어별 `Motion Scale`을 따릅니다.
- **교차축 드래그 입력**: 스크롤 축과 직교하는 방향으로 `Drag Trigger Distance` 이상 드래그하면 클릭과 스크롤을 취소하고 `OnNavigationInput`을 1회 발생시킵니다(예: 세로 리스트에서 항목을 좌우로 스와이프해 값 조절).
- **Rebuild 후 뷰포트 유지**: `SetListItems`로 목록을 다시 채워도 직전 driven item을 화면 안으로 유지하는 스크롤을 이어서 완료합니다.
- **포커스 비침범**: 마우스 휠 회전이나 호버만으로는 리스트가 포커스를 빼앗지 않습니다.

---

## 조립 방법

```text
ReciScrollBox
 └── ReciVerticalBox (또는 ReciHorizontalBox / ReciTileBox — 유일한 자식)
      └── ReciList
```

---

## API

| 구분 | 멤버 | 설명 |
| --- | --- | --- |
| **Property** | `Drag Trigger Distance` | 교차축 드래그 / 스크롤 드래그 인식 거리 |
| **Property** | `Wheel Scroll Amount` | 마우스 휠 1틱당 스크롤 거리 |
| **Property** | `Navigate With Mouse Wheel` | 휠 회전 시 단순 스크롤 대신 driven item 이동 여부 |
| **Property** | `Scroll Motion` | 보간 파라미터 (`ReciMotion`) |
| **Property** | `Inertia Deceleration` | 드래그 종료 후 관성 감속률 |

---

## 코드 & 데모

- **소스**: [`ReciScrollBox.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Widgets/ReciScrollBox.h) · [`ReciScrollBox.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Widgets/ReciScrollBox.cpp)
- **테스트**: [`ReciScrollBoxRebuildIntoViewTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciScrollBoxRebuildIntoViewTest.cpp) · [`ReciMotionTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciMotionTest.cpp)
- **데모**: **Lists** (`WBP_DemoListPage`)
