# 컨트롤 동작 계약 (States · Lists · Popups · Hints · Two-Level · Motion)

> **문서 체계**: [Docs 허브](../README.md) · [설계 허브 (`DESIGN.md`)](DESIGN.md) · [입력 라우팅](InputRouting.md) · **컨트롤 동작 (`Controls.md`)** · [확장 · 보고](Extending.md)

이 문서는 Reci Common UI의 **상태 모델, Lists, 팝업/드롭다운, Key Hints, Two-Level List, Motion**의 동작 계약을 정의합니다.

---

## 상태

| 상태 | 의미 | 수명 |
| --- | --- | --- |
| **Hover** | interactive element 위에 있는 pointer | pointer가 떠날 때까지; 기본적으로 navigation이나 selection을 바꾸지 않음 |
| **Focus** | 한 user에 대한 Slate의 입력 수신자 | layer가 닫히면 복원됨; key navigation 중에는 항상 보임 |
| **Driven item** | list의 navigation cursor | focus가 떠나도 유지됨; screen input이 focus 없이 drive할 수 있음 |
| **Selected / value** | control에 저장된 choice | focus, hover와 독립; single choice면 하나, Multi면 여럿 |
| **Pressed** | press feedback | release, 취소, capture loss까지 |
| **Confirm** | 상태가 아닌 event | 물리적 activation 한 번에 handler 하나 |

### Key Cursor 규칙

- 일반 list는 driven item을 focus된 entry로 옮깁니다. screen이 drive하는 selector는 `Focus On Navigation`을 끕니다.
- screen은 여러 selection과 cursor를 둘 수 있으며, command마다 목적지는 하나입니다.
- focus가 다른 곳에 있는 동안 screen key가 옮기는 driven item은 **key cursor**이며, 두 번째 outline 옆에서도 focus 외형을 입습니다.
- `Focus On Navigation`이 꺼진 list가 key cursor를 그립니다(`Show Driven Item Cursor` 기본값 켜짐 → entry에 `Set Key Cursor Visual` 호출). 그런 list 여럿을 번갈아 drive하는 screen은 쉬고 있는 list에서 이것을 끕니다.
- `Focus On Navigation`이 켜진 list는 key cursor를 그리지 않습니다.
- controller-backed source(two-level list)는 자신의 navigation과 selection coupling을 소유합니다.

---

## Lists

### List Role 표

| Role | Navigation | Pointer | Confirm |
| --- | --- | --- | --- |
| **Action menu** | driven item과 focus를 옮김 (`Selection Mode = None`) | action을 실행 | driven action을 실행 |
| **Immediate single choice** | cursor와 selection을 옮김 (`Selection Follows Navigation ✓`) | select | 완료하거나, 선언된 action을 실행 |
| **Explicit single choice** *(기본값)* | cursor만 옮김 | select | cursor를 commit한 뒤 완료 |
| **Multiple choice** | cursor를 옮김; set은 그대로 | toggle | set을 바꾸지 않고 완료 |
| **Value editor** | 진입; adjust하면 value가 바뀜 | adjust | 편집에 진입하거나 편집을 완료 |
| **Content scrolling** | viewport만 | drag로 scroll | 없음 |

### 동작 계약

- **기본값**: `Focus On Pointer Hover`, `Clear Selection On Focus Return`, `Selection Follows Navigation`, `Confirm On Item Click`은 꺼짐, `Show Driven Item Cursor`는 켜짐. 기본(`Single`) list는 **Explicit single choice**입니다.
- **자동 selection & 시각 구분**:
  - 자동 selection은 `Single` 전용이며 `Multi`를 item 하나로 줄이지 않습니다.
  - choice는 갱신이 예측 가능하고 빠를 때만 즉시 적용합니다. 느리거나 원격이거나 파괴적인 action은 명시적 activation이 필요합니다.
  - rounded outline은 focus용이며, hover와 selection은 role fill을 유지합니다.
- **Confirm**: enabled 상태와 interaction 상태를 검사하고, `Single` selection을 commit한 뒤, 유일한 completion event인 `On Item Confirmed`를 한 번 발생시킵니다. `Multi`는 절대 바꾸지 않으며, 빈 list에는 target이 없습니다.
- **Identity & Rebuild (`Set List Items`)**:
  - `Set List Items`와 reorder는 살아남은 object의 selection을 유지합니다(object를 새로 만드는 게임은 ID를 remap). 제거된 selection은 사라지고, 자동 `Single` choice는 유효한 cursor를 따릅니다.
  - disabled entry는 실행되지도 focus를 받지도 않으며, list 진입 시 첫 번째 enabled entry에 도달합니다.
  - **Rebuild 포커스 복원**: rebuild 전에 owning player의 focus가 list나 그 안에 있었으면 복원된 driven item으로 돌아갑니다. 그 item이 focus 불가(disabled/hidden)이면 첫 번째 enabled entry → focusable한 list 자신 → 그대로 유지 순으로 fallback합니다. 다른 곳의 focus는 그대로 두고, 나중에 list로 돌아오면 driven item에 도달합니다.
  - two-level list에서는 two-level list가 rebuild 뒤 focus를 focused parent의 row로 되돌립니다.
  - **ScrollBox 뷰포트 유지**: `Reci Scroll Box`는 rebuild 전에 driven item을 화면 안으로 옮기던 중이었으면, rebuild 뒤에도 새 entry(복원된 driven item 기준)에서 같은 일을 이어 갑니다.
- **Hold & Activatable Entry 보고**:
  - list는 Reci preprocessor에서 key-down 시점에 Accept를 받고 `Reci Scroll Box`는 entry click을 스스로 인식하므로 둘 다 CommonUI hold 없이 confirm합니다. hold를 요구하는 entry는 보고됩니다.
  - `CommonActivatableWidget`에서 파생된 entry class도 보고됩니다.
- **Looping Entries**:
  - looping scroll box(carousel)가 list의 `Reci Vertical Box`나 `Reci Horizontal Box`를 host하는 동안에만 entry를 반복합니다. 각 item은 index 하나와 selection 하나를 유지하며, 어느 copy를 click해도 그 item이 select됩니다. 그 밖의 곳이나 `Reci Tile Box` 안에서는 각 item이 한 번만 보이며 이는 보고됩니다.
  - `Set Looping Entries`는 실행 중에 이 설정을 바꾸며, item이 있는 list는 새 형태로 presentation을 다시 만듭니다(`Set Entry Widget Class`와 동일). 끄면 copy가 없어져 carousel이 처음·끝 item을 끝 padding으로 가운데에 놓고 navigation이 거기서 멈춥니다. `Set List Items` 전에 부르면 rebuild가 한 번으로 끝납니다.
- **Scroll · Advanced List · Layout Host**:
  - 선택하며 scroll하는 list는 scroll하면서 driven item을 바꿀 수 있습니다. 텍스트·정보 scroll view는 절대 selection을 바꾸지 않습니다.
  - carousel 밖에서 `Reci Advanced List`의 main item이 아닌 item을 click하면 그 item이 main item이 되며, `Confirm On Item Click`과 `Confirm Main Item On Click`이 켜져 있으면 같은 click으로 confirm까지 합니다.
  - Reci layout box는 자기 list의 layout을 소유하며, 그 설정이 list의 `ItemsBox` 설정을 대체하고 이는 보고됩니다.

---

## 팝업과 드롭다운

### 팝업 레이어 규칙

- 열린 popup(dropdown의 list)은 그 user의 key와 pointer에 대한 **최상위 layer**입니다.
- Back은 먼저 popup을 한 번에 한 layer씩 닫습니다.
- popup이 열린 동안 어떤 screen도 capture·action·stick을 받지 않고, popup 안의 Reci control만 focus로 가는 key를 받으며, 아래의 list는 절대 popup의 pointer를 받거나 popup 밖으로 focus를 끌어내지 않습니다.
- popup의 list가 거절한 key는 stock path로 갑니다. popup은 key-modal이 아니므로 Slate가 focus를 밖으로 옮겨 popup을 닫을 수 있고 CommonUI의 binding이 발동할 수 있습니다.

### Reci Dropdown 동작

- **구성**: popup Blueprint가 Reci layout box 안에 `Options`라는 이름의 `Reci List`(explicit single choice)를 제공합니다.
- **열기 & 탐색**: 열면 현재 option을 select하고 다음 tick에 그 option에 focus해 보이는 범위로 가져옵니다. navigation은 cursor를 옮길 뿐 value는 절대 바꾸지 않습니다.
- **확정 & 취소**:
  - option 위의 click이나 Accept는 고르고 닫습니다. `On Selection Changed`는 새 value일 때만 발생합니다.
  - Back, `Close Dropdown`, 그 밖의 모든 닫기는 value를 유지합니다.
  - `On Dropdown Open Changed`는 열기와 닫기를 매번 알립니다.
- **닫힘 후 포커스 복원**: focus가 option 안에 있는 채로 닫으면 ① 열 때 focus를 쥐고 있던 widget(dropdown을 host하는 focusable row 등) → ② 그 widget이 사라졌고 dropdown이 enabled·focusable하면 dropdown → ③ 그대로 유지 순으로 복원합니다.
- **Toggle 버튼 계약 & 검증**:
  - button은 popup의 toggle입니다: `Click Method = Mouse Down`, `Is Selectable`, `Is Toggleable`, `Interactable When Selected`.
  - 열린 popup의 anchor에서 시작한 press(mouse·touch)는 popup을 닫고, 그 release는 popup을 다시 열지 않습니다.
  - 위 4개 설정 중 하나를 바꾸면 compile 시 경고하고, 런타임에 한 번 보고하며, construction 시 재설정됩니다.
  - compiler는 layout box 밖의 `Options` list와 `Dropdown Popup Class` 없이 배치된 dropdown도 보고합니다.

---

## Key hints

- **Reci button의 hint (`InputActionWidget`)**:
  - `ReciFocusStyleButtonBase`가 drive하는 `Reci Mapped Key Text`입니다.
  - 표시 우선순위:
    1. 자기 key가 있으면 항상 표시: **Triggering(또는 Triggered) Input Action** → 없으면 **Hint Input Action**(표시 전용, Back처럼 screen이 대신 처리하는 key용)
    2. 그 밖의 button: **focus된 동안에만** click action 표시(hover 때는 비표시)
    3. disabled button: 비표시
  - CommonUI의 `Hide Input Action`, `Hide Input Action With Keyboard`, `Should Use Fallback Default Input Action`이 적용됩니다.
  - `InputActionWidget` 자리에 다른 `Common Action Widget`이 있으면 compile 시 경고합니다.
  - key가 없는 action은 아무것도 보이지 않으며, `Hide When Unmapped`는 켜진 채로 둡니다(꺼져 있으면 Reci가 켜고 한 번 경고하며 compiler도 경고).
- **Left-out keys (선점된 키 제외)**:
  - hint는 앞선 handler가 지금 가져가는 key를 뺍니다: ① 열린 popup의 Back ② capture 중인 screen(모든 key) ③ button 자신의 것이 아닌 suspend되지 않은 screen action ④ CommonUI binding보다 앞서는 focus된 widget의 Accept·direction·typing.
  - focus path 위의 screen이 map한 `Hint Input Action`은 그 screen이 key를 받고 그 action을 suspend하지 않는 동안 보입니다.
  - button의 activatable widget이 CommonUI active root 밖에 있는 동안(nested `Is Modal` dialog 아래) key는 보이지 않습니다.
  - hint는 변경을 한 프레임 안에 따라갑니다.
- **Hint line**:
  - list를 drive하는 key는 screen의 hint line에 둡니다(`Reci Mapped Key Text` + 필요 시 `Additional Input Actions`, 현재 device용).
  - 같은 순서로 key를 뺍니다: action을 map한 focus path 위의 등록된 screen → 없으면(click 및 Reci UI Input Data 아래 navigation은) focus된 widget → 그것도 아니면 CommonUI binding. active root 밖에서는 비표시.
  - `Key Capture Hint` line은 capture하는 동안 capture가 받는 key를 보이고, 그 밖에는 비표시입니다.
  - key-binding row는 device를 고정하고 모든 key를 보입니다.
- **Guide line (Bound Action Bar)**:
  - Reci button의 Triggering Input Action은 action의 description을 이름으로 하여 Bound Action Bar에 보입니다(`Show Triggering Action In Action Bar`).
  - bar의 button 안에 있는 key text는 CommonUI binding보다 먼저 가져가는 key를 뺍니다. in-place hint와 bar는 서로 독립입니다.
- **그리기 & 레이아웃 안정성**:
  - 현재 device와 gamepad type에 맞는 CommonUI controller data의 glyph → 없으면 이름(`Key Name Overrides` → 내장 짧은 이름).
  - 터치는 key-binding row의 hint를 뺀 모든 hint를 숨깁니다.
  - reserved width는 빠진 key까지 세며 모든 device에서 같습니다. button의 click key는 focus가 없어도 자리를 유지하므로 focus가 layout을 움직이지 않습니다.
  - deactivated screen의 hint는 페이드아웃하는 동안 key를 유지합니다.

---

## Two-level list

`ReciTwoLevelListBase`는 row마다 다른 axis의 child list를 담은 parent list(카테고리와 그 item들)에 대해 데이터, focus, selection, confirm, 입력을 연결합니다. asset은 바꾸지 않습니다.

- **Bases & 바인딩**:
  - list Blueprint: `ReciTwoLevelListBase` 파생, `ParentList`(`Reci List` 또는 `Reci Advanced List`, `BindWidget`) 포함.
  - row Blueprint: `ReciTwoLevelItemBase`(`ReciFocusStyleButtonBase` 파생, parent의 focus button) 파생, `ChildList`(`BindWidget`) 포함.
  - `ParentList`의 normal·main entry class는 `ReciTwoLevelItemBase` 파생.
  - child entry는 `CommonButtonBase` button을 담고 `ReciTwoLevelEntry`를 구현합니다. child button은 click과 selection을 받지만 **keyboard focus는 절대 받지 않습니다**.
- **Placement & 검증**:
  - 각 list는 `Reci Vertical Box`나 `Reci Horizontal Box`의 직접 child이고, 그 box는 선택적으로 `Reci Scroll Box`나 `Reci Carousel Scroll Box`의 유일한 child가 되며 모두 이름을 붙이지 않습니다(그 바깥은 자유).
  - 각 list의 box가 axis를 정합니다. **axis가 같거나 `Tile Box`이면 configuration error**이며 two-level navigation과 confirm이 막힙니다.
  - list Blueprint는 `ParentList` placement·entry class·`ChildList` 직교 axis를, row Blueprint는 `ChildList` placement·entry class를 compile 시 검사합니다. native tree나 런타임 변경 class는 build 시 class마다 한 번 로그에 남고 `Is Configuration Valid`가 `false`가 됩니다.
  - base는 box를 추가하거나 root·slot·size·alignment·padding을 교체하지 않습니다. 간격은 각 box의 `Item Spacing`, motion은 scroll box, normal/main design은 각 Advanced List에 둡니다(별도 main design의 `ChildList`도 bind됨). stock `Scroll Box`의 gesture는 통합되지 않습니다.
- **데이터**:
  - `Set Items`는 parent object들과 읽기 전용 child count provider Blueprint function(`Parent` 입력, `count` 출력)을 받습니다(별도 child object 없음).
  - row는 `Set List Item Object`에서 parent를 받고(`Parent Item`으로도 조회), child entry는 `Set Child Item(Parent, Child Index)`에서 child를 읽습니다. normal/main presentation은 같은 데이터를 받습니다.
  - `null` parent와 중복 parent는 빠지며, count가 0 이하면 empty row입니다.
  - `Refresh Items`는 count를 다시 읽고 rebuild, `Refresh Presentation`은 binding 재검사 후 rebuild합니다. navigation과 motion은 절대 rebuild하지 않습니다.
- **입력 & 이벤트**:
  - parent axis → parent focus 이동, child axis → child 선택.
  - parent click → 그 parent에 focus; child click → 그 parent에 focus + 그 child 선택. key와 drag도 같은 axis를 따릅니다.
  - wrap하지 않는 끝이나 configuration error일 때 direction은 Slate로 갑니다. focus가 list를 떠날 수는 있지만(안에서 누른 key는 끝에서 멈춤) 절대 row 안으로 들어가지는 않습니다. `Wrap Navigation`이나 Stop rule은 focus를 안에 둡니다.
  - drag는 그 axis의 viewport로 가며, viewport가 없으면 swipe마다 item 하나씩 옮깁니다. inactive row의 inertia는 choice를 유지합니다. wheel은 parent viewport나 list로 갑니다.
  - Confirm 입력이나 `Confirm Selection`만 confirm합니다(click·drag·empty row에서는 절대 confirm 안 함).
  - 이벤트: `On Focused Parent Changed`(parent, index), `On Selection Changed`(+ child index), `On Confirmed`(+ child index).
- **Child selection**:
  - 기본적으로 row마다 독립입니다.
  - `Synchronize Child Selection`(런타임: `Set Synchronize Child Selection`)은 index 하나를 공유하며 짧은 row에서는 마지막 child로, empty row에서는 `-1`로 clamp됩니다(짧은 row에 focus해도 shared index는 낮아지지 않음).
  - `Set Items` 재호출 시 parent identity와 child index로 state를 복원합니다(reorder 뒤에는 게임이 새 index로 `Set Selected Child Index` 호출).
- **Presentation**: `ReciTwoLevelEntry`의 선택적 `Update Two Level State`는 parent focused 여부, child selected 여부, 두 index를 바뀌었을 때만 전달합니다(row base도 구현). emphasis는 `ReciListEntryEmphasis`로 도착합니다.
- **Bind 중 Override 규칙**:
  - bind된 동안 base는 box와 viewport의 입력을 coordinator로 한 번씩 routing하고 자체 입력을 끄며, 다음을 override합니다: `Selection Mode`(parent `None`, child `Single`), `Clear Selection On Focus Return`(꺼짐), `Allow Pointer Hover`(base의 값), Advanced List의 `Main Presentation Follows Focus`·`Confirm Main Item On Click`(꺼짐).
  - `Confirm On Item Click`, `Selection Follows Navigation`, `Looping Entries`는 적용되지 않습니다. unbind하면 복원됩니다.
  - 작성자가 기본값과 다르게 둔 override/무시 속성은 compile 시와 런타임에 한 번 경고합니다. bind된 동안 바뀐 `Allow Pointer Hover`는 한 번 경고하고 재설정됩니다.

---

## Motion

Slate의 animated scroll(`FInterpTo`)과 inertia(`FInertialScrollManager`, explicit Euler)는 프레임 레이트에 의존하므로, Reci의 viewport는 **`ReciMotion`을 통해서만** 움직이며 Slate는 애니메이션 없이만 scroll시킵니다.

- **Drag & Glide**: drag는 content를 1:1로 움직입니다. drag 뒤의 glide는 smoothed velocity로부터 어떤 프레임 레이트에서든 같은 거리를 가며, 이 velocity는 pointer가 멈춰 있는 동안 감쇠합니다.
- **Motion Scale (`UReciMotionSubsystem`)**:
  - player별 `Set Motion Scale` 값을 따르고, 없으면 `Default Motion Scale`을 씁니다(owning player가 없을 때도 동일).
  - `1.0` = full motion / `0.0` = viewport와 carousel이 glide 없이 즉시 target 이동 / 사이 값 = duration·time constant·glide가 비율만큼 축소(drag는 항상 1:1).
  - 플러그인은 선호값을 저장하지 않습니다(게임이 저장·복원).
  - `Set Display Scale`은 절대 애니메이션하지 않습니다.
