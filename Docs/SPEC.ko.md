# Reci Common UI 구현 스펙

[English](SPEC.md) · **한국어**  
> 설계·규칙은 [DESIGN.md](DESIGN.md), 튜토리얼은 [Guide.ko.md](Guide.ko.md), 테스트·트러블슈팅은 [Operations.md](Operations.md)를 참고하세요.

플러그인이 제공하는 클래스·속성·이벤트와 UI 조립 방법을 에디터 표시 이름 기준으로 정리합니다(C++ 이름이 다르면 괄호 병기). 사람과 AI 에이전트 공용 레퍼런스입니다.

---

## 설정

아래 4가지는 모두 필수입니다.

| 위치 | 설정 |
| --- | --- |
| Engine > General Settings > Default Classes | **Game Viewport Client Class** = `CommonGameViewportClient`(또는 그 subclass) |
| Engine > User Interface > Focus | **Render Focus Rule** = `Never` |
| Game > Common Input Settings > Input | **Enable Enhanced Input Support** ✓, **Input Data** = `ReciUIInputData` Blueprint subclass |
| `Config/DefaultEngine.ini` | `[ConsoleVariables]` `CommonUI.ShouldVirtualAcceptSimulateMouseButton=0` |

- **Input Data subclass**: `Navigation Up/Down/Left/Right Action`, `Enhanced Input Click Action`, `Enhanced Input Back Action` 지정(`Mapped Keys Replace Default Keys` ✓).
- **에디터 재시작**: Viewport Client, Enhanced Input support, Input Data 변경 후 필수.
- **C++ / 선택 설정**: 확장 위젯을 쓰는 C++ 모듈은 `ReciCommonUIWidgets` 의존(BP 불필요). 선택 설정은 Project Settings > Plugins > Reci Common UI(`Tab Navigation`, `Stick Dominant Axis`, `Default Motion Scale`).

---

## 구조

참조는 아래로만 향하고, 아래 layer는 `On…` event dispatcher로 위에 요청합니다.

| Layer | 부모 class | 맡는 것 |
| --- | --- | --- |
| **Composer** | `CommonActivatableWidget` (Auto Activate ✓) | map당 1개. Input Mapping 추가, `Stack`·`ModalStack` 보유, 첫 Screen push, dispatcher 연결, modal push, map 이동 |
| **Screen** | `ReciActivatableWidget` (Auto Activate ✗) | 한 화면의 layout, 입력, 초기 focus, Back. 그 밖은 `On…` dispatcher로 요청 |
| **공용 widget·data** | `ReciFocusStyleButtonBase` / `UserWidget` / `Object` | entry, button, hint, item data(**`CommonActivatableWidget` 상속 금지**) |
| **Reci Common UI** | C++ | list, scrolling, focus, screen input, key hint |

- **Level Blueprint (`BeginPlay`)**: `Create Widget`(Composer, player controller 0) → `Add to Viewport` → `Set Input Mode UI Only` → `Set Show Mouse Cursor` ✓.
- **Composer (`Construct`)**: `Get Owning Player` → `Get EnhancedInputLocalPlayerSubsystem` → `Add Mapping Context` → `Stack` `Push Widget`(Screen).

### 위젯 계층 패턴

```text
일반 스크롤 : Reci Scroll Box > Reci Vertical/Horizontal/Tile Box > Reci List (Is Variable ✓)
캐러셀      : Reci Carousel Scroll Box > Reci Vertical/Horizontal Box > Reci List / Advanced List (Looping Entries ✓)
Two-Level   : [Scroll/Carousel] > Box > ParentList → Row(ReciTwoLevelItemBase) > [Scroll/Carousel] > 직교 Box > ChildList
드롭다운    : Reci Dropdown Popup > Reci Vertical/Horizontal Box > Options (Reci List, BindWidget)
```

---

## Class

### Core module (`ReciCommonUI`)

| Class / Interface | 용도 | 주요 Property · Function · Event |
| --- | --- | --- |
| **Reci Activatable Widget** (`UReciActivatableWidget`) | Screen·dialog 기본 클래스(장치 전환 시 무오버라이드 포커스 유지) | `Desired Focus Widget`, `Is Back Handler`, `Is Modal` |
| **Reci List** (`UReciList`) | item별 persistent widget list | **Prop**: `Entry Widget Class`, `Selection Mode`, `Focus On Navigation`, `Selection Follows Navigation`, `Confirm On Item Click`, `Allow Pointer Hover`, `Focus On Pointer Hover`, `Show Driven Item Cursor`, `Looping Entries`<br>**Fn**: `Set List Items`, `Set Text List Items`, `Set Looping Entries`, `Add/Insert/Remove/Clear`, `Set/Get Driven Item Index`, `Get Hosted Focus Target`, `Get Hosted Entry Button`, `Set/Get Focused/Selected Item (Index)`, `Confirm Focused Item`<br>**Ev**: `On Item Selected/Selection Changed/Focused/Driven/Clicked/Confirmed`, `On Navigation Input(Direction)` |
| **Reci Vertical / Horizontal / Tile Box** | list layout host & key handler | `Item Spacing`, `Wrap Navigation` · Horizontal: `Fill Entries` · Tile: `Entry Size`, `Fixed Columns`, `Flow Orientation` |
| **Reci Scroll Box** | 프레임 독립 viewport | `Drag Trigger Distance`, `Wheel Scroll Amount`, `Navigate With Mouse Wheel`, `Scroll Motion`, `Inertia Deceleration` |
| **Reci Focus Style Button Base** | button·entry base(CommonUI Style focus) | `Style`, `Focus On Hover`, `Hint Input Action`, `Show Triggering Action In Action Bar`, `Max Display Scale`, `Triggering Enhanced Input Action` · **Fn**: `Set Key Cursor Visual`, `Set Display Scale` |
| **Reci Mapped Key Text** | action의 현재 device key 표시 | `Enhanced Input Action`, `Additional Input Actions`, `Key Device`, `Style`, `Hide When Unmapped`(✓), `Key Capture Hint`, `Key Name Overrides` · **Fn**: `Set Enhanced Input Actions`, `Shows Keys` · **Ev**: `On Shows Keys Changed` |
| **Reci Dropdown Base / Popup** | dropdown 버튼과 팝업 | `Dropdown Popup Class`, `Dropdown Entry Widget Class` · **Fn**: `Set Dropdown Options/Enum`, `Set Selected Index`, `Open/Close/Toggle Dropdown` · **Ev**: `On Selection Changed`, `On Dropdown Open Changed` |
| **Reci Text Block** | 줄 수 제한 Common Text | `Max Lines` |
| **Reci UI Input Data** | Enhanced Input Navigation/Click/Back | `Navigation Up/Down/Left/Right Action`, `Mapped Keys Replace Default Keys` |
| **Reci List Item** / **Text List Item** / **Entry Emphasis** *(Interface)* | entry 바인딩 & 강조 | `Event Set List Item Object`, `Event Set List Item Text`(`Reci Text List Item Button Base` 기본 제공), `Event On Item Emphasis Changed(0–1)` |
| **Reci Screen Input** *(Interface)* & Library | stock routing 불가 screen key | `Handle Reci Screen Action`, `Is Reci Screen Action Suspended`, `Handle Reci Screen Key`, `Is Capturing Reci Screen Keys` · **Lib**: `Register/Unregister Screen Input`, `Check Screen Reachability`, `Is Key Mapped To Action` |
| **Reci Motion Subsystem** | 플레이어별 motion scale | `Set Motion Scale`, `Get Motion Scale` |

### 선택 module (`ReciCommonUIWidgets`)

| Class / Interface | 용도 | 주요 Member |
| --- | --- | --- |
| **Reci Carousel Scroll Box** | 선택 항목 중앙 정렬 looping carousel | `Snap To Closest Item`, `Snap Delay`, `Center Motion`, `Presentation Blend Distance` · `Set/Get Centered Item Index` · `On Centered Item Changed` |
| **Reci Advanced List** | item별 두 번째 main presentation | `Main Entry Widget Class`, `Initial Main Item Index`, `Main Presentation Follows Focus`, `Confirm Main Item On Click` |
| **Reci Two Level List Base / Item Base / Entry** | 직교 축 parent-child list | `ParentList`/`ChildList`(`BindWidget`), `Synchronize Child Selection` · `Set Items(Items, Child Count provider)`, `Select Child`, `Confirm Selection` · `On Focused Parent Changed`, `On Selection Changed`, `On Confirmed` · Entry: `Set Child Item`, `Update Two Level State` |

---

## 조립 방법

### Screen 안의 list
1. **Hierarchy**: `Reci Vertical/Horizontal/Tile Box` > `Reci List`(`Is Variable` ✓). 스크롤 시 `Reci Scroll Box`가 box를 유일한 child로 감쌉니다.
2. **List**: `Entry Widget Class` 지정. `Selection Mode`는 [DESIGN.md, Lists](DESIGN.md#lists) role 기준(`None` / `Single` / `Multi`).
3. **Item**: `Construct`에서 object 생성 후 `Set List Items` 호출. 이후 변경 시 object를 고쳐 `Set List Items` 재호출(포커스·스크롤 유지).
4. **좌우 값 변경**: `On Navigation Input`에서 교차축만 처리(`Get Hosted Entry Button(Get Driven Item Index)`).

### Entry widget
- 부모 `Reci Focus Style Button Base` + 인터페이스 `Reci List Item`(`Event Set List Item Object`에서 cast·표시 갱신).
- 안쪽 button(−, +)은 `Is Focusable` 끄기. `Style`은 Class Defaults에서 지정.

### 자기 key를 가진 button & Key hint line
- **자기 key**: `Triggering Enhanced Input Action` 지정 + button tree에 이름 **`InputActionWidget`** 인 `Reci Mapped Key Text` 배치. screen이 대신 처리하는 key(Back 등)는 `Hint Input Action` 사용.
- **Hint line**: list drive key는 screen의 `Reci Mapped Key Text`에 배치하고 `On Shows Keys Changed`에서 `Shows Keys == false`면 `Hidden`으로 설정(터치에서 자리 유지하며 숨김).

### 초기 focus · Back · Modal dialog
- **초기 focus**: Screen·dialog는 `Reci Activatable Widget` 상속 + **`Desired Focus Widget`** 지정(override 불필요). 시작 focus가 다르면 `Construct`에서 `Set List Items` 뒤 `Set Driven Item Index(0, Give Focus ✓)`.
- **Back**: `Is Back Handler` ✓ + `On Handle Back Action` override(`true` 반환). `Escape`와 `Backspace` 함께 매핑(PIE에서는 `Backspace`로 확인).
- **Modal dialog**: `Is Modal` ✓, `Is Back Handler` ✓, `Desired Focus Widget` 지정. Screen `On…Requested` → Composer `ModalStack` push → `On Closed` 결과를 Screen 함수로 반환.

### Screen key (stock routing으로 안 될 때만)
1. Screen에 `Reci Screen Input` 구현.
2. activation에 `Register Screen Input(self)`, deactivation에 `Unregister Screen Input`.
3. Screen Input Mapping action을 `Handle Reci Screen Action`에서 처리(`true` 반환, trigger/modifier 미적용).
4. 키 캡처는 `Is Capturing Reci Screen Keys`가 `true`일 때 `Handle Reci Screen Key` 사용.
5. `Check Screen Reachability`로 미도달 컨트롤·액션 점검.

---

## 하지 말 것

- entry 안에 control이 있는 list에 CommonUI `List View` / `Tile View` 금지(`Reci List` 사용; 반대로 긴 단순 list는 `List View`).
- entry·공용 widget의 `CommonActivatableWidget` 상속 금지.
- key 이름 하드코딩 금지, `Hide When Unmapped` 끄기 금지, button key를 `Hint Input Action` + screen branch로 구현 금지.

## 확인

빌드·102개 자동화 테스트 실행 커맨드, `LogReciCommonUI` 경고 해결, PIE 4종 디바이스 체크리스트는 [Operations.md](Operations.md)를 따릅니다.
