# ReciList & Layout Box

`UReciList`는 아이템마다 살아 있는 엔트리 위젯을 유지하는 **Persistent 리스트**이며, `ReciVerticalBox` · `ReciHorizontalBox` · `ReciTileBox`가 레이아웃과 방향키 내비게이션을 호스팅합니다.

---

## 언제 사용하나요

- 엔트리 내부에 **−/+ 버튼, 드롭다운, 값 조절 컨트롤**이 있어 포커스가 엔트리 안으로 들어가야 할 때
- 목록을 `SetListItems`로 갱신해도 **현재 포커스·선택·스크롤 위치를 유지**해야 할 때
- 캐러셀, 다중 선택 격자, 2단계 리스트의 기반 목록으로 쓸 때

::: info 긴 단순 목록
`ReciList`는 모든 엔트리를 메모리에 유지(비-가상화)합니다. 내부 컨트롤이 없는 수백 개 이상의 단순 목록은 Unreal 기본 `CommonListView`를 사용하세요.
:::

---

## 조립 방법

```text
ReciScrollBox (스크롤이 필요할 때만)
 └── ReciVerticalBox (또는 ReciHorizontalBox / ReciTileBox)
      └── ReciList (Is Variable ✓)
```

1. 레이아웃 박스의 직접 자식으로 `ReciList`를 배치하고 **`Is Variable`**을 켭니다.
2. `Entry Widget Class`에 `ReciFocusStyleButtonBase` 파생 + `IReciListItem` 구현 위젯을 지정합니다.
3. 역할에 맞게 `Selection Mode`를 고릅니다: Action Menu / Value Editor = `None`, 단일 선택 = `Single`, 다중 선택 = `Multi`.
4. `Construct`에서 `UObject` 배열을 만들어 `SetListItems`를 호출합니다.

---

## List Roles

| Role | `Selection Mode` | 주요 설정 |
| --- | :---: | --- |
| **Action Menu** | `None` | 방향 이동으로 포커스 이동, 클릭/Accept 시 실행 |
| **Explicit Single** *(기본값)* | `Single` | 방향 이동은 커서만 이동, Accept/클릭 시 선택 확정 |
| **Immediate Single** | `Single` | `Selection Follows Navigation` ✓ (이동 즉시 선택) |
| **Multiple Choice** | `Multi` | 클릭/Accept로 항목별 선택 토글 |
| **Value Editor** | `None` | 교차축 `On Navigation Input`으로 항목 값 증감 |

---

## Layout Hosts

| 클래스 | 용도 | 주요 속성 |
| --- | --- | --- |
| **`ReciVerticalBox`** | 세로 배치 · 상하 이동 | `Item Spacing`, `Wrap Navigation` |
| **`ReciHorizontalBox`** | 가로 배치 · 좌우 이동 | `Item Spacing`, `Wrap Navigation`, `Fill Entries` |
| **`ReciTileBox`** | 2D 격자 · 4방향 이동 | `Item Spacing`, `Wrap Navigation`, `Entry Size`, `Fixed Columns`, `Flow Orientation` |

---

## API (`UReciList`)

| 구분 | 멤버 |
| --- | --- |
| **Properties** | `Entry Widget Class`, `Selection Mode`, `Focus On Navigation`, `Selection Follows Navigation`, `Confirm On Item Click`, `Allow Pointer Hover`, `Focus On Pointer Hover`, `Show Driven Item Cursor`, `Looping Entries` |
| **Functions** | `SetListItems`, `SetTextListItems`, `SetLoopingEntries`, `Add/Insert/RemoveItem`, `ClearListItems`, `Set/GetDrivenItemIndex`, `GetHostedFocusTarget`, `GetHostedEntryButton`, `Set/GetFocusedItem(Index)`, `Set/GetSelectedItem(Index)`, `ConfirmFocusedItem` |
| **Events** | `OnItemSelected`, `OnItemSelectionChanged`, `OnFocusedItemChanged`, `OnDrivenItemChanged`, `OnItemClicked`, `OnItemConfirmed`, `OnNavigationInput(Direction)` |
| **Interfaces** | `IReciListItem` (`SetListItemObject`), `IReciTextListItem` (`SetListItemText`), `IReciListEntryEmphasis` (`OnItemEmphasisChanged`) |

---

## 코드 & 데모

- **소스**: [`ReciList.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Widgets/ReciList.h) · [`ReciList.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Widgets/ReciList.cpp) · [`ReciListLayoutBox.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Widgets/ReciListLayoutBox.h)
- **테스트**: [`ReciInteractionContractTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciInteractionContractTest.cpp) · [`ReciListRebuildFocusTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciListRebuildFocusTest.cpp) · [`ReciTileBoxTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciTileBoxTest.cpp)
- **데모**: **Lists** (`WBP_DemoListPage`), **Grid** (`WBP_DemoGridPage`)
