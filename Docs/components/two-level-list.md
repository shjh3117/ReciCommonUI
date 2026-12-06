# ReciTwoLevelList

`UReciTwoLevelListBase` *(선택 모듈 `ReciCommonUIWidgets`)* 는 **부모 축(카테고리)과 직교하는 자식 축(옵션 리스트 또는 캐러셀)**의 데이터, 포커스, 선택, 확정을 하나로 묶어 주는 2단계 리스트 컴포넌트입니다.

---

## 핵심 기능

- **직교 축 통합 입력**: 부모 축(예: 상하)은 행 포커스를, 자식 축(예: 좌우)은 자식 선택을 담당합니다. 키보드 포커스는 항상 부모 행(`ReciTwoLevelItemBase`)에 머물고 자식 엔트리는 포커스를 받지 않아 포커스 꼬임을 방지합니다.
- **가벼운 데이터 모델**: 별도의 자식 오브젝트 배열 없이 `SetItems(Items, ChildCountProvider)`로 `(Parent, ChildIndex)` 쌍을 바인딩합니다.
- **선택 동기화 옵션**: 기본적으로 행마다 독립 선택을 유지하며, `Synchronize Child Selection`을 켜면 공유 인덱스를 모든 행에 적용합니다(짧은 행은 마지막 인덱스로, 빈 행은 `-1`로 clamp).
- **컴파일·런타임 배치 검증**: 부모·자식이 같은 축이거나 `Tile Box`를 사용하면 컴파일·런타임 오류를 보고하고 `IsConfigurationValid()`가 `false`가 됩니다.

---

## 조립 방법

```text
ReciTwoLevelListBase (list Blueprint)
 └── [선택: Scroll / Carousel] > ReciVerticalBox > ParentList (BindWidget)
      └── Row (ReciTwoLevelItemBase)
           └── [선택: Scroll / Carousel] > ReciHorizontalBox > ChildList (BindWidget)
                └── Child Entry (CommonButtonBase + IReciTwoLevelEntry)
```

---

## API

| 구분 | 멤버 |
| --- | --- |
| **Bindings** | 리스트: `ParentList` (`BindWidget`) · 행: `ChildList` (`BindWidget`) |
| **Properties** | `Synchronize Child Selection` |
| **Functions** | `SetItems(Items, ChildCountProvider)`, `RefreshItems`, `RefreshPresentation`, `SelectChild`, `ConfirmSelection`, `SetSynchronizeChildSelection`, `IsConfigurationValid` |
| **Events** | `OnFocusedParentChanged`, `OnSelectionChanged`, `OnConfirmed` |
| **Entry Interface** | `IReciTwoLevelEntry`: `SetChildItem(Parent, ChildIndex)`, `UpdateTwoLevelState` |

---

## 코드 & 데모

- **소스**: [`ReciTwoLevelListBase.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Public/Widgets/ReciTwoLevelListBase.h) · [`ReciTwoLevelListBase.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Private/Widgets/ReciTwoLevelListBase.cpp) · [`ReciTwoLevelListBinding.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Private/Widgets/ReciTwoLevelListBinding.cpp)
- **테스트**: [`ReciTwoLevelListTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Private/Tests/ReciTwoLevelListTest.cpp) · [`ReciDemoTwoLevelPageTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUIWidgets/Private/Tests/ReciDemoTwoLevelPageTest.cpp)
- **데모**: **Two-Level** (`WBP_DemoTwoLevelPage`, `W_DemoTwoLevelList`, `W_DemoTwoLevelRow`, `W_DemoTwoLevelChild`)
