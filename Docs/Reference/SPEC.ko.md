# Reci Common UI 구현 스펙 (Reference)

[English](SPEC.md) · **한국어**  
> **문서 체계**: [Docs 허브](../README.md) · [가이드](../Guide.ko.md) · **구현 스펙 (`SPEC.ko.md`)** · [설계 허브 (`DESIGN.md`)](../Architecture/DESIGN.md) · [테스트](../Operations/Testing.md) · [트러블슈팅](../Operations/Troubleshooting.md)

이 문서는 플러그인이 제공하는 **클래스·속성·함수·이벤트**와 **UI 조립 레시피**를 정의합니다. 화면을 만드는 사람과 AI 에이전트 공용 레퍼런스입니다. 규칙의 배경과 상세 계약은 [DESIGN.md](../Architecture/DESIGN.md)를 참고하세요.

이름은 Unreal Editor가 보여 주는 그대로입니다(Details, Palette, Blueprint node). C++ 이름이 다르면 괄호 안에 적습니다.

## 빠른 찾기

| 하고 싶은 일 | 바로가기 |
| --- | --- |
| 프로젝트 초기 필수 설정 4가지 | [설정](#설정) |
| Composer → Screen 4계층 구조 & 시작 흐름 | [구조](#구조) |
| Core / 선택 모듈 클래스 · 속성 · 이벤트 사전 | [Class](#class) |
| List · Entry · Button · Key Hint · Focus · Back · Modal · Screen Key 조립 | [조립 방법](#조립-방법) |
| 자주 하는 실수 방지 목록 | [하지 말 것](#하지-말-것) |
| 로그 · 자동화 테스트 · PIE 검증 | [확인](#확인) |

---

## 설정

아래 4가지는 모두 필수입니다.

| 위치 | 설정 |
| --- | --- |
| Engine > General Settings > Default Classes | **Game Viewport Client Class** = `CommonGameViewportClient`(또는 그 subclass) |
| Engine > User Interface > Focus | **Render Focus Rule** = `Never` |
| Game > Common Input Settings > Input | **Enable Enhanced Input Support** ✓, **Input Data** = `ReciUIInputData`의 Blueprint subclass |
| `Config/DefaultEngine.ini` | `[ConsoleVariables]` `CommonUI.ShouldVirtualAcceptSimulateMouseButton=0` |

- **Input Data subclass**: `Navigation Up/Down/Left/Right Action`, `Enhanced Input Click Action`, `Enhanced Input Back Action`을 지정합니다. `Mapped Keys Replace Default Keys`는 ✓로 둡니다.
- **에디터 재시작**: Viewport Client, Enhanced Input support, Input Data를 바꾸면 에디터를 재시작합니다.
- **C++ module**: 확장 위젯을 쓰는 C++ module은 `ReciCommonUIWidgets`에 의존합니다. Blueprint는 불필요합니다.
- **선택 설정**: Project Settings > Plugins > Reci Common UI에서 `Tab Navigation`(켜짐), `Stick Dominant Axis`(켜짐), `Default Motion Scale`(1.0)을 조정할 수 있습니다.

---

## 구조

모든 UI는 네 layer로 만듭니다. 참조는 아래로만 향하고, 아래 layer는 event dispatcher로 위에 요청합니다.

| Layer | 부모 class | 맡는 것 |
| --- | --- | --- |
| **Composer** | `CommonActivatableWidget`, **Auto Activate** ✓ | map마다 하나. UI Input Mapping Context 추가, `Stack`과 `ModalStack`(둘 다 Common Activatable Widget Stack) 보유, Construct에서 첫 Screen push, Screen의 `On…` dispatcher 연결, modal push, map 전환 |
| **Screen** | `ReciActivatableWidget`, Auto Activate 꺼짐 | 한 화면의 layout, 입력, 초기 focus, Back. 그 밖의 일은 `On…` dispatcher로 요청 |
| **공용 widget·data** | `ReciFocusStyleButtonBase`(button, entry), `UserWidget`(표시), `Object`(item data) | entry, button, hint, item data. **`CommonActivatableWidget` 상속 금지** |
| **Reci Common UI** | C++ | list, scrolling, focus, screen input, key hint |

- **Level Blueprint (`BeginPlay`)**: `Create Widget`(Composer, Owning Player = player controller 0) → `Add to Viewport` → `Set Input Mode UI Only` → `Set Show Mouse Cursor` ✓.
- **Composer (`Construct`)**: `Get Owning Player` → `Get EnhancedInputLocalPlayerSubsystem` → `Add Mapping Context` → `Stack`의 `Push Widget`(Screen class).

### 표준 위젯 계층 트리

```text
[일반 스크롤 리스트]
Reci Scroll Box
 └── Reci Vertical Box (또는 Reci Horizontal Box / Reci Tile Box)
      └── Reci List (Is Variable ✓)

[루핑 캐러셀]
Reci Carousel Scroll Box
 └── Reci Horizontal Box (또는 Reci Vertical Box)
      └── Reci List 또는 Reci Advanced List (Looping Entries ✓)

[Two-Level 리스트]
Reci Two Level List Base
 └── [선택: Scroll/Carousel] > Reci Vertical Box > ParentList (BindWidget)
      └── Row (Reci Two Level Item Base)
           └── [선택: Scroll/Carousel] > Reci Horizontal Box > ChildList (BindWidget)

[드롭다운 팝업]
Reci Dropdown Popup
 └── Reci Vertical Box (또는 Horizontal) > Options (Reci List, BindWidget)
```

---

## Class

### Core module (`ReciCommonUI`)

#### 화면 · 리스트 · 레이아웃 · 뷰포트

| Class | 용도 | 주요 Property | 주요 Function / Event |
| --- | --- | --- | --- |
| **Reci Activatable Widget** (`UReciActivatableWidget`) | Screen·dialog 기본 클래스. 장치 전환 시 화면 안의 유효한 focus를 override 없이 유지 | `Desired Focus Widget`, `Is Back Handler`, `Is Modal` | *(동적 target이 필요할 때만 `Get Desired Focus Target` override)* |
| **Reci List** (`UReciList`) | item마다 살아 있는 widget을 두는 persistent list | `Entry Widget Class` (`ItemWidgetClass`), `Selection Mode`, `Focus On Navigation`, `Selection Follows Navigation`, `Confirm On Item Click`, `Allow Pointer Hover`, `Focus On Pointer Hover`, `Show Driven Item Cursor`, `Looping Entries` | **Fn**: `Set List Items`, `Set Text List Items`, `Set Looping Entries`, `Add/Insert/Remove Item`, `Clear List Items`, `Set/Get Driven Item Index`, `Get Hosted Focus Target`, `Get Hosted Entry Button`, `Set/Get Focused Item (Index)`, `Set/Get Selected Item (Index)`, `Confirm Focused Item`<br>**Ev**: `On Item Selected`, `On Item Selection Changed`, `On Focused Item Changed`, `On Driven Item Changed`, `On Item Clicked`, `On Item Confirmed`, `On Navigation Input(Direction)` |
| **Reci Vertical / Horizontal / Tile Box** | list의 layout host이자 key handler | `Item Spacing`, `Wrap Navigation` · Horizontal: `Fill Entries` · Tile: `Entry Size`, `Fixed Columns`, `Flow Orientation` | *(직접 child인 `Reci List`를 자동 호스팅)* |
| **Reci Scroll Box** | layout box를 담는 프레임 독립 viewport | `Drag Trigger Distance`, `Wheel Scroll Amount`, `Navigate With Mouse Wheel`, `Scroll Motion`, `Inertia Deceleration` | *(유일한 child로 Reci layout box 배치)* |

#### 버튼 · 키 힌트 · 드롭다운 · 텍스트

| Class | 용도 | 주요 Property | 주요 Function / Event |
| --- | --- | --- | --- |
| **Reci Focus Style Button Base** (`UReciFocusStyleButtonBase`) | 모든 button·entry의 base. CommonUI Style로 focus 표시 | `Style`, `Focus On Hover`, `Hint Input Action`, `Show Triggering Action In Action Bar`, `Max Display Scale`, *(CommonUI `Triggering Enhanced Input Action` 적용)* | **Fn**: `Set Key Cursor Visual`, `Set Display Scale` |
| **Reci Mapped Key Text** (`UReciMappedKeyText`) | input action의 현재 device key(glyph/이름) 표시 | `Enhanced Input Action`, `Additional Input Actions`, `Key Device`, `Style`, `Hide When Unmapped` (✓ 유지), `Key Capture Hint`, `Key Name Overrides` | **Fn**: `Set Enhanced Input Actions`, `Shows Keys`<br>**Ev**: `On Shows Keys Changed` |
| **Reci Dropdown Base**, **Reci Dropdown Popup** | 드롭다운 버튼과 팝업(`Options` 바인딩) | `Dropdown Popup Class`, `Dropdown Entry Widget Class` | **Fn**: `Set Dropdown Options`, `Set Dropdown Enum`, `Set Selected Index`, `Open/Close/Toggle Dropdown`<br>**Ev**: `On Selection Changed`, `On Dropdown Open Changed` |
| **Reci Text Block** | 줄 수 제한이 있는 Common Text | `Max Lines` | — |

#### 입력 데이터 · 인터페이스 · 서브시스템 · 라이브러리

| Class / Interface | 용도 | 주요 Member |
| --- | --- | --- |
| **Reci UI Input Data** (`UReciUIInputData`) | Enhanced Input 기반 Navigation/Click/Back 설정 | `Navigation Up/Down/Left/Right Action`, `Mapped Keys Replace Default Keys` |
| Interface **Reci List Item** | 일반 entry widget 구현 인터페이스 | `Event Set List Item Object(Item Object)` |
| Interface **Reci Text List Item** | `Set Text List Items` 및 dropdown entry 인터페이스 | `Event Set List Item Text` (기본 구현 base: `Reci Text List Item Button Base`, `ItemTextBlock` 바인딩) |
| Interface **Reci List Entry Emphasis** | 선택 사항, viewport가 drive하는 entry 강조 | `Event On Item Emphasis Changed(0–1)` |
| Interface **Reci Screen Input** (`IReciScreenInput`) | stock routing으로 전달 불가한 screen key 처리 | `Handle Reci Screen Action`, `Is Reci Screen Action Suspended`, `Handle Reci Screen Key`, `Is Capturing Reci Screen Keys` · **Library**: `Register Screen Input`, `Unregister Screen Input`, `Check Screen Reachability` |
| **Reci Common UI Blueprint Library** | 입력 보조 함수 | `Is Key Mapped To Action` |
| **Reci Motion Subsystem** | 플레이어별 motion scale 제어 | `Set Motion Scale`, `Get Motion Scale` |

### 선택 module (`ReciCommonUIWidgets`)

| Class / Interface | 용도 | 주요 Property | 주요 Function / Event |
| --- | --- | --- | --- |
| **Reci Carousel Scroll Box** | selected item을 중앙에 놓는 looping carousel | `Snap To Closest Item`, `Snap Delay`, `Center Motion`, `Presentation Blend Distance` | **Fn**: `Set Centered Item Index`, `Get Centered Item (Index)`<br>**Ev**: `On Centered Item Changed` |
| **Reci Advanced List** | item마다 두 번째 main presentation을 가진 `Reci List` | `Main Entry Widget Class`, `Initial Main Item Index`, `Main Presentation Follows Focus`, `Confirm Main Item On Click` | *(`Reci List` 멤버 상속)* |
| **Reci Two Level List Base**, **Reci Two Level Item Base**, interface **Reci Two Level Entry** | 직교 axis의 child list를 가진 parent row 구조 | `Synchronize Child Selection` *(list는 `ParentList`, row는 `ChildList`를 `BindWidget`)* | **Fn**: `Set Items(Items, Child Count provider)`, `Select Child`, `Confirm Selection`<br>**Ev**: `On Focused Parent Changed`, `On Selection Changed`, `On Confirmed`<br>**Entry**: `Set Child Item`, `Update Two Level State` |

---

## 조립 방법

### Screen 안의 list

1. **Hierarchy**: `Reci Vertical Box`(또는 `Horizontal`, `Tile`) > **`Reci List`**(`Is Variable` ✓). 스크롤이 필요하면 `Reci Scroll Box` > `Reci Vertical Box` > `Reci List`(box는 scroll box의 유일한 child).
2. **List**: **`Entry Widget Class`** 지정. **`Selection Mode`** 는 [Controls.md, Lists](../Architecture/Controls.md#lists)의 role에 따릅니다(action menu·value editor는 `None`, 단일 선택은 `Single`, 다중 선택은 `Multi`).
3. **Item**: `Construct`에서 item object 생성 후 **`Set List Items`** 호출. 이후 변경 시 object를 수정하고 `Set List Items`를 다시 호출하면 focus는 같은 item으로 돌아오고 `Reci Scroll Box`가 그 item을 화면 안에 유지합니다.
4. **key로 value 바꾸기**: Left/Right는 **`On Navigation Input`** 에서 처리합니다(`Switch on EReciNavigationDirection`, 대상은 `Get Hosted Entry Button(Get Driven Item Index)`). list 자신의 축은 연결하지 않습니다.

### Entry widget

- **부모와 interface**: 부모는 `Reci Focus Style Button Base`, Class Settings > Implemented Interfaces에 **`Reci List Item`** 추가.
- **Item**: `Event Set List Item Object`에서 Item Object를 item class로 cast해 저장하고 표시 갱신.
- **안쪽 button** (−, +): `Is Focusable`을 꺼서 focus가 entry에 남게 함.
- **Style**: Class Defaults에서 `Style` 지정. 안의 Common Text는 button style의 text style을 받음.

### 자기 key를 가진 button

- **자기 key**: **`Triggering Enhanced Input Action`** 지정(screen이 active인 동안 해당 key가 button을 누름).
- **button 위 key 표시**: button tree에 이름이 정확히 `InputActionWidget`인 `Reci Mapped Key Text` 배치.
- **screen이 대신 처리하는 key** (예: Back): 표시 전용인 `Hint Input Action` 지정.

### Key hint line

- **Widget**: action을 지정한 `Reci Mapped Key Text` (`Set Enhanced Input Actions`, 또는 `Enhanced Input Action` + `Additional Input Actions`).
- **자리를 유지하며 숨기기**: `On Shows Keys Changed`에서 `Shows Keys`가 `false`이면 Visibility를 `Hidden`으로 설정(터치에서는 key 없음).
- **어떤 key**: list를 drive하는 key는 button이 아니라 여기에 둡니다.

### 초기 focus

- **부모 class**: Screen과 dialog는 **`Reci Activatable Widget`** 을 상속합니다.
- **Desired Focus Widget**: Class Defaults > Interaction > **`Desired Focus Widget`** 에 첫 focus 대상(예: `Reci List`나 button)을 지정합니다. `Get Desired Focus Target` override 없이도 input method 변경 시 화면 안의 유효한 focus가 유지됩니다(동적 target이 필요할 때만 override).
- **시작 focus**: 시작 focus가 `Desired Focus Widget`과 다르거나(데모: target은 tab row `Pages`, 시작은 Lists page 첫 entry) `Construct`에서 특정 entry에 바로 focus를 주려면 `Set List Items` 다음에 **`Set Driven Item Index(0, Give Focus ✓)`** 를 호출합니다.

### Back

- **Screen Class Defaults**: **`Is Back Handler`** ✓.
- **On Handle Back Action override**: screen의 Back을 처리하고 `true` 반환. override가 없으면 Back이 screen을 deactivate하고 `Stack`이 pop합니다.
- **Back mapping**: Back은 `Escape`와 `Backspace`에 함께 map합니다. Play In Editor에서는 `Escape`가 에디터 Stop key로 가므로 `Backspace`로 확인합니다.

### Modal dialog

- **Dialog**: **`Is Modal`** ✓, `Is Back Handler` ✓, 첫 action을 **`Desired Focus Widget`** 으로 지정한 `Reci Activatable Widget`.
- **요청**: Screen이 `On…Requested` dispatcher 호출 → Composer가 dialog를 `ModalStack`에 push하고 닫힘 dispatcher(데모: `On Closed`)를 바인딩 → 결과를 Screen function으로 전달.
- **아래 Screen**: dialog가 열린 동안 입력을 받지 않고 힌트도 key를 숨깁니다.

### Screen key (stock routing으로 안 될 때만)

focus가 다른 곳에 있는 동안 list를 drive하는 key나, key-down 시점으로 시간을 재는 press 등에 씁니다.

1. **구현**: Screen에 **`Reci Screen Input`** 인터페이스 구현.
2. **등록**: activation 때 **`Register Screen Input(self)`**, deactivation 때 **`Unregister Screen Input`** 호출.
3. **Mapping**: Screen의 Input Mapping action이 **`Handle Reci Screen Action`** 으로 도착. 처리한 action마다 `true` 반환(trigger·modifier 미적용).
4. **Key capture** (key-binding editor): `Is Capturing Reci Screen Keys`가 `true`인 동안 `Handle Reci Screen Key` 사용.
5. **확인**: **`Check Screen Reachability`** 로 key나 힌트가 빠진 control·action 점검.

---

## 하지 말 것

- **Class**:
  - entry 안에 control이 있는 list에 CommonUI `List View` / `Tile View`를 쓰지 않습니다 → **`Reci List`** 사용.
  - entry나 공용 widget을 `CommonActivatableWidget`에서 파생하지 않습니다(Reci가 가장 가까운 activatable을 소속 screen으로 인식).
- **Key**:
  - 텍스트에 key 이름을 하드코딩하지 않습니다 → 모든 key는 `Reci Mapped Key Text`로 action에서 표시.
  - `Hide When Unmapped`를 끄지 않습니다.
  - button의 key를 `Hint Input Action` + screen branch 조합으로 만들지 않습니다 → **`Triggering Enhanced Input Action`** 사용.
- **긴 list**: `Reci List`는 모든 entry를 살려 둡니다. entry 안에 control이 없는 긴 list는 `List View`를 씁니다.

---

## 확인

- **로그 & 컴파일 경고**: Reci는 처리 불가 구성을 Blueprint 컴파일 경고 또는 `LogReciCommonUI`로 1회 보고합니다. 모든 경고를 수정합니다([Troubleshooting.md](../Operations/Troubleshooting.md)).
- **자동화 테스트**: 코드·에셋 변경 후 전체 회귀 테스트 102건을 실행합니다([Testing.md](../Operations/Testing.md#자동화-테스트-실행)).
- **Play In Editor 수동 확인**: 키보드, 게임패드, 마우스, 터치(`Editor Preferences > Play > Use Mouse for Touch`) 4종 디바이스로 다음을 점검합니다.
  - 시작 시 focus가 보임
  - 모든 control에 direction key로 도달 가능
  - hint가 device에 따라 바뀌고 터치에서 숨김(레이아웃 위치 고정)
  - Back 동작(PIE에서는 `Backspace`)
