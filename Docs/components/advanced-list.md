# ReciAdvancedList

`UReciAdvancedList` *(선택 모듈 `ReciCommonUIWidgets`)* 는 아이템마다 **일반(Normal) 디자인과 강조(Main) 디자인 두 가지 엔트리 프레젠테이션**을 전환할 수 있는 `ReciList` 확장 위젯입니다.

---

## 핵심 기능

- **이중 프레젠테이션**: `Entry Widget Class`(일반)와 `Main Entry Widget Class`(강조)를 아이템별로 관리하며 두 프레젠테이션 모두 같은 아이템 데이터를 받습니다.
- **포커스 연동 전환**: `Main Presentation Follows Focus`를 켜면 포커스가 이동하는 항목이 자동으로 Main 프레젠테이션으로 전환됩니다.
- **클릭 확정 제어**: 캐러셀 밖에서 비-Main 항목을 클릭하면 Main으로 승격하며, `Confirm On Item Click`과 `Confirm Main Item On Click`이 함께 켜져 있으면 같은 클릭으로 Confirm까지 실행합니다.

---

## API

`ReciList`의 모든 멤버를 상속하며 아래 속성을 추가로 제공합니다.

| 구분 | 멤버 | 설명 |
| --- | --- | --- |
| **Property** | `Main Entry Widget Class` | 강조(Main) 상태에 사용할 엔트리 위젯 클래스 |
| **Property** | `Initial Main Item Index` | 초기 Main 아이템 인덱스 |
| **Property** | `Main Presentation Follows Focus` | 포커스 이동에 맞춰 Main 프레젠테이션 자동 전환 |
| **Property** | `Confirm Main Item On Click` | 비-Main 클릭으로 승격할 때 동시 Confirm 여부 |

---

## 코드 & 테스트

- **소스**: [`ReciAdvancedList.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Public/Widgets/ReciAdvancedList.h) · [`ReciAdvancedList.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Private/Widgets/ReciAdvancedList.cpp) · [`ReciAdvancedListEntryHost.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Private/Widgets/ReciAdvancedListEntryHost.cpp)
- **테스트**: [`ReciAdvancedListContractTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Private/Tests/ReciAdvancedListContractTest.cpp)
