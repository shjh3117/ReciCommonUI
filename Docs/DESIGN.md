# Reci Common UI 설계

> 실전 조립·API 사전은 [SPEC.ko.md](SPEC.ko.md), 빌드·테스트·트러블슈팅은 [Operations.md](Operations.md)를 참고하세요.  
> 모든 코드 변경은 이 문서의 규칙으로 판단하며, 미달 항목은 [Known deviations](#known-deviations)에 기록합니다.

동작 규칙은 [W3C APG keyboard practices](https://www.w3.org/WAI/ARIA/apg/practices/keyboard-interface/)를 Unreal에 맞게 옮기고 [CommonUI input technical guide](https://dev.epicgames.com/documentation/en-us/unreal-engine/commonui-input-technical-guide-for-unreal-engine?application_version=5.7)를 따릅니다(웹 ARIA/WCAG 비주장, native Slate focus·accessibility 유효).

**목차**: [목적](#목적) · [원칙](#원칙) · [소유권](#소유권) · [화면 구조](#화면-구조) · [프로젝트 설정](#프로젝트-설정) · [상태 & Lists](#lists) · [Input routing](#input-routing) · [포인터·팝업·Key hints](#포인터와-터치) · [Two-level & Motion](#two-level-list) · [확장·보고](#확장과-보고) · [Known deviations](#known-deviations)

---

## 목적

CommonUI의 `ListView`는 entry를 재활용하고 row 단위로만 focus를 옮겨 **entry 내부 컨트롤에 focus가 닿지 않으며**, hover·focus·selection·confirm도 느슨하게 묶여 있습니다. Reci Common UI는 엔진 시스템을 대체하지 않고 **세 가지 gap**만 메웁니다.

1. **persistent entries의 list**: item마다 살아 있는 widget을 유지해 entry 안 컨트롤에 focus를 주고, driven item·focus return·key cursor·centring을 selection과 분리합니다.
2. **하나의 interaction model**: hover, focus, selection, confirm이 분리되어 키보드·게임패드·마우스·터치에서 동일하게 동작합니다.
3. **선택적 input layer**: stock routing이 못 하는 persistent list navigation, focus보다 앞서는 screen key, key-down time seam, Enhanced Input 기반 Slate navigation을 맡습니다. 등록된 control·screen·popup이나 유지 중인 key/stick deflection이 있을 때만 preprocessor를 설치하고, 마지막 것이 사라진 다음 프레임에 제거합니다.

**모듈 경계**:
- **`ReciCommonUI` (Core)**: interaction model, input layer, 기본 위젯, extension point. 엔진·CommonUI·Enhanced Input에만 의존(`ReciCommonUIWidgets` 미참조).
- **`ReciCommonUIWidgets` (선택)**: carousel, advanced list, two-level list 등 presentation form. Core public API만 사용하며 미배치 시 비용 0.

---

## 원칙

1. **Stock 우선, 명시된 gap만 개입**: CommonUI·Enhanced Input·UMG·Slate가 하는 일은 맡기고 사본을 두지 않습니다(active layer, `Is Modal`, input mode, focus, action key는 stock에서 직접 조회). 가로채는 경로의 stock widget(text entry, key selector)은 계속 동작합니다.
2. **단일 목적지, 선언된 순서, 처리한 것만 consume**: 입력은 local user의 handler 하나로만 가며([Input routing](#input-routing) 순서), 처리했거나 장치 변경으로 focus가 이동했거나 non-dominant stick key일 때만 consume합니다. 한 press는 최대 1회 confirm하며 repeat·release는 screen이 바뀌어도 원래 목적지로만 갑니다.
3. **수명이 다른 state 분리**: hover, focus, driven item, selection, pressed, confirm은 독립입니다. hover는 selection/value를 절대 안 바꾸며, navigation은 opt-in(`Single`의 `Selection Follows Navigation`)으로만 selection을 바꿉니다. layout·장치 변경은 choice를 절대 안 바꿉니다.
4. **한정된 효과, 안전한 기본값, 조용한 무시 금지**: Reci 미사용 screen에서는 무개입·비용 0. 전역 변경(navigation config, Tab, default key 억제)은 opt-in(`Reci UI Input Data`·프로젝트 설정). 처리 불가 설정은 [보고](#확장과-보고)합니다.
5. **보이는 focus, 자체 style**: key 사용 중 focus와 key cursor는 항상 보입니다. CommonUI style slot(`Hovered` + focus outline)을 재사용하며 hover는 outline을 그리지 않습니다.
6. **진실한 키 힌트**: 키 이름 하드코딩 금지. 현재/지정 device의 player binding만 표시하며, 앞선 handler가 선점한 키는 제외합니다.
7. **C++ 동작, Blueprint 외형**: 동작은 C++ base, 계층·외형은 Widget Blueprint 소유. 작성된 hierarchy를 편집·교체하지 않고 compiler가 검사하는 bound name/placement로 찾습니다.
8. **작은 조각, 관심사별 단일 owner**: list source(데이터·selection·focus return), layout host(topology·layout), viewport(scroll), carousel(centring), motion(보간), screen(screen key), owner(popup 수명), CommonUI(layer focus 복원).
9. **데이터 무지**: list는 임의의 `UObject`를 받으며 object identity가 키입니다.
10. **게임 중립·자기 완결**: 게임 종속 언급 금지. 모든 공개 기능은 데모 또는 게임 없는 테스트로 입증합니다.
11. **의존성보다 seam**: 외부 기능(device key time 등)은 seam으로 연결하며 미연결 시에도 동작합니다.
12. **모든 디바이스, 하나의 모델**: 4종 디바이스 동일 명령·상태(차이: 마우스만 hover, 터치는 key-binding row 외 힌트 숨김, pointer click은 release 완료, stick은 threshold step). 장치 전환 시 choice 불변·active screen 내 유효 focus 유지·비가시 target 오작동 금지.
13. **방향 이동 & 도달 가능성**: 모든 Reci control은 directional navigation으로 도달·조작 가능(예외: direction key를 screen action이 직접 받는 screen은 대체 key+힌트 제공 및 `RegisterScreenInput` / `Check Screen Reachability` 검사; entry 내부 nested control은 수동 확인). `Tab`은 `Tab Navigation`이 켜져 있으면 Slate처럼 이동(APG 의도적 예외).
14. **안정된 presentation**: entry는 persist(비-가상화; 긴 list는 `ListView`). motion은 프레임 독립이며 motion scale을 따릅니다.
15. **작고 입증된 public surface**: 모든 공개 Blueprint/C++ entry point·extension point는 사용처·문서·테스트를 가지며 작업당 방법 하나만 제공합니다. 내부 배관은 `"Internal"` 주석 + 가능하면 `private`/`friend`, legacy/shim 금지.

---

## 소유권

| Owner | 소유하는 것 |
| --- | --- |
| **Core (`ReciCommonUI`)** | list semantics · input preprocessor(pointer hit target, capture, hover/leave, repeat·release, popup layer, screen-input dispatch, stick owner·dominant axis) · style focus visual · hint key choice · player navigation config · scroll·motion·scale · emphasis protocol · looping copy/hook |
| **ReciCommonUIWidgets** | carousel centring·looping · advanced list 두 번째 presentation · two-level list · 이후 presentation form |
| **게임** | layout·style·Widget BP · 데이터·semantic ID · list role · screen key·등록 · 프로젝트 설정 · screen lifecycle·Back · seam 연결 · motion 선호 저장 · accessibility label |
| **CommonUI / Enhanced Input / Slate** | CommonUI(activation·stack·modality·input mode·focus 복원·click/Back·Triggering/persistent binding·Action Bar·style·input method) · Enhanced Input(binding·remapping) · Slate(focus·hit path·direction 변환·외부 navigation·accessibility) |

---

## 화면 구조

UI는 **Composer → Screen → 공용 widget·data → ReciCommonUI** 4계층으로 구성합니다. **참조는 아래로만**, 요청은 위로 event dispatcher로 보냅니다.

```mermaid
flowchart TB
  Level["Level BP (BeginPlay: Composer 생성 및 Input Mode 설정)"] --> Composer["Composer (CommonActivatableWidget, Auto Activate)"]
  Composer -->|"Push to Stack"| Screen["Screen (ReciActivatableWidget, Auto Activate Off)"]
  Composer -->|"Push to ModalStack"| Modal["Modal Dialog (ReciActivatableWidget, Is Modal)"]
  Screen -.->|"On... Dispatcher"| Composer
  Modal -.->|"On Closed Dispatcher"| Composer
  Screen --> Shared["공용 Widget · Data (ReciFocusStyleButtonBase / UserWidget / UObject)"]
  Shared --> Reci["ReciCommonUI / ReciCommonUIWidgets (C++)"]
```

| Layer | 부모 class | 역할 / 금지 사항 |
| --- | --- | --- |
| **Composer** | `CommonActivatableWidget` (Auto Activate ✓) | map당 1개. Input Mapping 추가, `Stack`/`ModalStack` 보유, 첫 Screen push, dispatcher 연결, modal push, map 이동 / Screen 내부 layout·list 조작 금지 |
| **Screen** | `ReciActivatableWidget` (Auto Activate ✗) | 화면 표시, 입력, 초기 focus(`Desired Focus Widget`), Back / Composer·타 Screen 참조, map·modal 직접 제어 금지 |
| **공용 widget·data** | `ReciFocusStyleButtonBase` / `UserWidget` / `Object` | entry, button, hint, item data / Screen 참조 및 **`CommonActivatableWidget` 상속 금지**(가장 가까운 activatable을 소속 screen으로 인식하기 때문) |
| **ReciCommonUI** | C++ | list, scroll, carousel, focus, screen input, key hint / 게임 module 참조 금지 |

- **초기 focus**: Screen·dialog는 `UReciActivatableWidget`을 상속해 **Desired Focus Widget**을 지정합니다. 화면 안의 보이고 enabled인 control이 이미 focus를 쥐고 있으면 장치 변경 시에도 override 없이 그 자리에 유지됩니다. 시작 focus가 target과 다르면 `Construct`에서 직접 focus를 줍니다.
- **하위 page & Modal**: 하위 page(`UserWidget`)도 dispatcher로 Screen에 요청하고 Screen이 Composer에 중계합니다. `Is Modal` dialog가 `ModalStack`에 열려 있는 동안 아래 Screen은 입력을 받지 않고 힌트를 숨깁니다.
- **확장**: split-screen·modular UI는 Composer를 Lyra Primary Game Layout 형태로 확장합니다.

---

## 프로젝트 설정

- **Game Viewport Client Class**: `CommonGameViewportClient`(또는 subclass).
- **Common Input Settings**: **Enable Enhanced Input Support** ✓, **Input Data** = click·Back·4방향 navigation action을 가진 **`Reci UI Input Data`**(`Mapped Keys Replace Default Keys` 기본값 ✓ — 켜면 해당 device의 Slate default key 대체, 끄면 추가; 마우스/터치는 절대 navigation key 아님). Enhanced Input support 꺼진 경우 보고.
- **Render Focus Rule**: `Never`(style focus 위 Slate 사각형 방지).
- **`Config/DefaultEngine.ini`**: `[ConsoleVariables]`에 **`CommonUI.ShouldVirtualAcceptSimulateMouseButton=0`**(꺼야 게임패드 Accept가 cursor click으로 바뀌지 않고 focus로 감).
- **선택 설정 (`Project Settings > Plugins > Reci Common UI`)**: `Tab Navigation`(켜짐), `Stick Dominant Axis`(켜짐), `Default Motion Scale`(1.0). Navigation 설정은 opt-in 중에만 player config를 교체·복원하며 local player 생성 시 로드.
- **C++**: 확장 위젯 사용 시 `ReciCommonUIWidgets` 의존(Blueprint 불필요).

---

## Lists

### 상태 분리

| 상태 | 의미 / 수명 |
| --- | --- |
| **Hover** | pointer 위 요소(이탈까지; 기본으로 focus·selection 불변) |
| **Focus** | user별 Slate 입력 수신자(layer 닫히면 복원; key 중 항상 표시) |
| **Driven item** | list navigation cursor(focus 이탈 시에도 유지; `Focus On Navigation` 꺼진 list가 `Show Driven Item Cursor`로 key cursor 표시) |
| **Selected / value** | 저장된 choice(focus·hover와 독립; Single 1개, Multi 여럿) |
| **Pressed / Confirm** | Pressed는 release·취소·capture loss까지 / Confirm은 상태가 아닌 1회 event |

### List Role

| Role | Navigation | Pointer | Confirm |
| --- | --- | --- | --- |
| **Action menu** (`None`) | driven item + focus 이동 | action 실행 | driven action 실행 |
| **Immediate single** (`Single` + `Selection Follows Navigation`) | cursor + selection 이동 | select | 완료 / action 실행 |
| **Explicit single** *(기본값: `Single`)* | cursor만 이동 | select | cursor commit 후 완료 |
| **Multiple choice** (`Multi`) | cursor만 이동 | toggle | set 불변으로 완료 |
| **Value editor** (`None`) | 진입 후 adjust | adjust | 편집 진입/완료 |
| **Content scrolling** | viewport만 | drag scroll | 없음 |

### 핵심 List 규칙

- **기본값**: `Focus On Pointer Hover`, `Clear Selection On Focus Return`, `Selection Follows Navigation`, `Confirm On Item Click` 모두 꺼짐, `Show Driven Item Cursor` 켜짐. 자동 selection은 `Single` 전용이며 느리거나 파괴적인 action은 명시적 activation 사용.
- **Confirm**: enabled/interaction 검사 → `Single` selection commit → `On Item Confirmed` 1회 발생(`Multi` 불변, 빈 list 무동작).
- **Identity & Rebuild (`Set List Items`)**: object identity로 selection 유지(새 object 생성 시 게임이 ID remap). disabled entry는 실행·focus 불가, 진입 시 첫 enabled entry로 이동.
  - rebuild 전 focus가 list 안에 있었으면 복원된 driven item → 첫 enabled entry → focusable list 자신 → 유지 순으로 복원(two-level은 focused parent row로 복원).
  - `Reci Scroll Box`는 rebuild 전 driven item을 화면 안으로 옮기던 중이었으면 rebuild 후 새 entry에서도 이어서 스크롤.
- **Hold / Activatable / Layout 보고**: list Accept·click은 hold 없이 confirm하므로 hold entry와 `CommonActivatableWidget` 파생 entry는 보고됩니다. Reci layout box 설정이 `ItemsBox` 설정을 대체하며 보고됩니다.
- **Looping Entries**: looping scroll box(carousel)가 host하는 Vertical/Horizontal Box에서만 entry를 복제(item당 index·selection 1개 유지). Tile Box나 비루핑 뷰포트에서는 보고. `Set Looping Entries`는 런타임 토글(item 존재 시 presentation rebuild).
- **Advanced List**: carousel 밖에서 비-main item 클릭 시 main으로 승격하며 `Confirm On Item Click` + `Confirm Main Item On Click` 켜짐이면 같은 click에 confirm.

---

## Input routing

```mermaid
flowchart TD
  In["입력 도착 (Local User / Active Layer)"] --> Mode{"Input Mode = Menu 또는 All?"}
  Mode -->|No: Game| Stock["Stock Path (CommonUI / Slate / Enhanced Input)"]
  Mode -->|Yes| Raw{"Text Field 또는 선택 중인 Key Selector Focus?"}
  Raw -->|Yes| Stock
  Raw -->|No| Guard{"Reci layer 장치 변경 focus 이동 key-down\n또는 Non-dominant stick key?"}
  Guard -->|Yes| Absorb["Consume (repeat·release 포함 차단)"]
  Guard -->|No| Popup{"열린 Popup 있음?"}
  Popup -->|Yes| PopupHandle["Popup Back 닫기 → Popup 안 Reci List"]
  PopupHandle -->|미처리| Stock
  Popup -->|No| Screen["가장 안쪽 등록 Screen부터:\n1. Key Capture → 2. Screen Action (Is Modal에서 체인 종료)"]
  Screen -->|미처리| Ctrl["Focus된 Reci Control"]
  Ctrl -->|미처리| Stock
```

- **격리·Repeat·Key-up**: local user·active layer별 격리(screen push/pop·focus 이동 뒤 2차 bubble 금지). Accept·Back repeat는 Reci가 받았거나 Reci layer에서 시작되면 release까지 차단(direction은 repeat 허용). key-up은 Reci가 key-down을 받았거나 focus 이동 후 Reci layer에서 stock path가 받은 Accept/Back release 시 consume.
- **Raw input**: text field나 선택 중인 key selector에 focus가 있으면 popup Back 포함 전부 비켜섬. 비선택 key selector는 Accept를 받고 direction은 Slate에 맡기며 상위 Reci control보다 우선.
- **Sticks**:
  - deflection당 owner 1개(threshold 복귀·방향 전환·non-dominant 전환까지 유지; 거절된 deflection은 통째로 Slate로). Reci config는 각 stick 값에 1회만 답해 거절된 step도 Slate에 도달.
  - **Stick Dominant Axis**: Unity uGUI `StandaloneInputModule` 방식(더 많이 민 1축만 이동; 90도 이내 첫 repeat는 delay, 90도 이상 틀면 rate, 중립 복귀 시 리셋; XInput poll 순서상 대각선 첫 poll은 X 우선).
  - screen action의 stick-direction key(기본 0.2s/0.1s repeat)도 non-dominant 시 Reci layer에서 차단되며, screen이 매핑한 direction에서는 stick이 focus를 옮기지 않음.
- **Screen Input (`IReciScreenInput`) & Raw Key Capture**:
  - activation 때 `RegisterScreenInput`, deactivation 때 `UnregisterScreenInput`(미구현·미등록·trigger/modifier는 보고).
  - 수신 조건: activated + 보임 + enabled + 내부 focus + CommonUI active root 안 + `Menu`/`All` 모드 + popup 없음 + raw input 아님. `IsReciScreenActionSuspended`가 `true`이면 건너뜀(나머지는 `HandleReciScreenAction`이 `true` 반환).
  - `FReciInputFocusCoordinator::SetEventTimeResolver`는 screen action에 전달되는 key-down·repeat마다 1회 호출.
  - Raw key capture(`IsCapturingReciScreenKeys` → `HandleReciScreenKey`)는 screen action·focus navigation보다 우선(열린 popup Back만 최우선). `IsKeyMappedToAction`으로 매핑 조회.
- **Dialog Modality & Persistent Binding**:
  - dialog는 CommonUI `ModalStack` 또는 `Is Modal` 사용(Reci 자체 dialog modality 없음). 새 root는 첫 paint 후 active, `Set Is Activatable Tree Enabled` 꺼지면 active root 없음.
  - 모든 dialog 아래 동작(볼륨 등)은 CommonUI `Is Persistent Binding` 사용(Reci·focus widget 거절 후 발동; 가려지지 않는 layout에 배치).
- **Focus 배치 (`UReciActivatableWidget`)**:
  - 활성화·상위 layer 닫힘·input method 변경 시 자기 소속(nested activatable 제외)의 보이고 enabled인 control이 이미 focus 중이면 그 `UWidget`을 반환해 focus 유지.
  - 이미 focus된 widget에 대한 `UWidget::SetUserFocus` 지연 요청은 input method 변경 직후 취소해 같은 프레임 click 복귀 방지; `UEditableTextBox` 내부 `SEditableText` 등 복합 Slate child는 `None` 반환으로 편집 보호.
  - 그 외엔 `BP_GetDesiredFocusTarget` 또는 `Desired Focus Widget` 반환(`Auto Restore Focus` 켜짐 시 CommonUI cache 우선).

---

## 포인터와 터치

- **대상 분리**: pointer는 hit target, key는 focus/command target. hover·list 이탈·wheel은 절대 focus를 가져가지 않음. 이미 focus를 가진 list만 driven item으로 복원(`Reset Last Focused Item On Focus Return` 켜짐 시 첫 enabled entry).
- **Click/Tap & Carousel**: 유효한 release에서 완료(drag·capture loss 취소, 두 번째 손가락 금지). carousel 옆 카드 클릭은 centring+select, 중앙 카드 클릭만 confirm.
- **교차축 Drag**: `Reci Scroll Box` 축을 가로지르는 drag는 `Drag Trigger Distance` 초과 시 1회 `On Navigation Input` 발생(시작 entry가 driven item이 됨, 옆 carousel 카드는 centring만, scroll/click 안 함). handler 바인드 중 Vertical/Horizontal list는 교차축을 Slate에 넘기지 않음.
- **Nested control**: entry 안의 −/+·dropdown·key selector press는 그 control 소유.

### 팝업과 드롭다운

- 열린 popup은 해당 user의 최상위 layer(Back은 1 layer씩 닫기; screen input·아래 list 차단; 단 key-modal은 아니므로 외부 focus 이동 시 닫힐 수 있음).
- `Reci Dropdown`: layout box 안 `Options`(`Reci List`, explicit single). 열면 현재 option select + 다음 tick focus; navigation은 value 불변; click/Accept 확정·닫기(`On Selection Changed`는 값 변경 시만); Back/`Close Dropdown` 취소(value 유지); `On Dropdown Open Changed` 매번 발생.
- 닫힘 포커스 복원: 열 때 focus 있던 widget → dropdown(enabled·focusable 시) → 유지.
- toggle 버튼 4개 설정(`Click Method=Mouse Down`, `Is Selectable`, `Is Toggleable`, `Interactable When Selected`) 변경·`Options` 배치 오류·`Dropdown Popup Class` 누락은 compile/runtime 보고. 열린 anchor press는 닫고 release에서 재오픈 금지.

### Key hints

- **Reci button (`InputActionWidget`, `Reci Mapped Key Text`)**: `Triggering(ed) Input Action` → 없으면 `Hint Input Action` → 그 외 button은 **focus 중에만** click action(hover 비표시, disabled 비표시). CommonUI hide flags 적용. `Hide When Unmapped`는 ✓ 유지(꺼짐·다른 Action Widget 사용 시 보고).
- **Left-out keys**: ① 열린 popup Back ② capture 중 screen(모든 key) ③ suspend되지 않은 타 screen action ④ CommonUI binding보다 앞서는 focus widget의 Accept·direction·typing. active root 밖(모달 아래)에서는 숨김. 1프레임 내 반영.
- **Hint line & Bound Action Bar**: list drive key는 screen hint line(`Additional Input Actions`, `Key Capture Hint`, key-binding row는 device 고정). `Show Triggering Action In Action Bar`로 Bound Action Bar에 표시(독립).
- **그리기**: CommonUI controller data glyph → `Key Name Overrides` → 내장 짧은 이름. 터치는 key-binding row 외 숨김. reserved width는 빠진 key 포함·모든 device 동일(focus·숨김으로 layout 안 흔들림). deactivated screen은 페이드아웃 중 유지.

---

## Two-level list

- **구조 & 검증**: `ReciTwoLevelListBase`(`ParentList` `BindWidget`) + row `ReciTwoLevelItemBase`(`ChildList` `BindWidget`) + child entry(`CommonButtonBase`, `ReciTwoLevelEntry`, **keyboard focus 금지**). 각 list는 `Reci Vertical/Horizontal Box` 직접 child(+ 선택 `Reci Scroll/Carousel Scroll Box` 유일 child). **동일 축이거나 `Tile Box`이면 configuration error**(`Is Configuration Valid = false`, compile/runtime 보고).
- **데이터**: `Set Items(Items, Child Count provider)` — row는 `Set List Item Object`, child는 `Set Child Item(Parent, Child Index)`. null·중복 parent 제외, count ≤ 0은 empty row. `Refresh Items` / `Refresh Presentation`으로만 rebuild(navigation·motion 중 절대 rebuild 안 함).
- **입력 & 선택**: parent 축 = parent focus, child 축 = child select. click·drag·wheel은 각 축을 따르며 Confirm 입력/`Confirm Selection`만 confirm(click·drag·empty row 미확정). 이벤트: `On Focused Parent Changed`, `On Selection Changed`, `On Confirmed`. `Synchronize Child Selection` 시 shared index를 짧은 row는 마지막 child, empty는 `-1`로 clamp. `Update Two Level State`·`ReciListEntryEmphasis` 지원.
- **Bind 중 Override**: coordinator가 입력 routing하며 `Selection Mode`(parent `None`, child `Single`), `Clear Selection On Focus Return`(✗), `Allow Pointer Hover`, Advanced List `Main Presentation Follows Focus`/`Confirm Main Item On Click`(✗) override; `Confirm On Item Click`·`Selection Follows Navigation`·`Looping Entries` 미적용(unbind 시 복원, 기본값 외 설정·런타임 hover 변경 보고).

### Motion

- Slate의 프레임 의존 `FInterpTo`/`FInertialScrollManager` 대신 **`ReciMotion`** 만 사용. drag는 1:1, glide는 smoothed velocity 기반 프레임 독립 거리(정지 시 감쇠).
- `UReciMotionSubsystem::SetMotionScale`(없으면 `Default Motion Scale`): `1.0` 풀 모션, `0.0` 즉시 이동(glide 없음), 사이 값은 비례 축소(drag 1:1 유지). 플러그인은 값 미저장. `Set Display Scale` 비애니메이션.

---

## 확장과 보고

```mermaid
flowchart TD
  Start["새 위젯 / 기능"] --> Q1{"외형 · 스타일 · 게임 전용 규칙?"}
  Q1 -->|Yes| Game["게임 Widget BP / Game 모듈"]
  Q1 -->|No| Q2{"interaction model · input layer · extension point 필수?"}
  Q2 -->|Yes| Core["ReciCommonUI (Core)\n(위젯 지식 대신 extension point 추가)"]
  Q2 -->|No| Widgets["ReciCommonUIWidgets (선택 모듈)\n(Core public API만 사용)"]
```

- **입력 배치**: button 자체 key → `Triggering Enhanced Input Action` / screen이 대신 처리하는 key → screen Back·action + `Hint Input Action` / focus 무관·key-down 타이밍 → `IReciScreenInput` / key-binding → Raw key capture / dialog 차단 → `ModalStack`·`Is Modal` / 상시 key → Persistent CommonUI binding.
- **보고**: Blueprint compiler 검사, validity query(`Is Configuration Valid`, `Check Screen Reachability`), `LogReciCommonUI` 1회 경고(`ReciReport.h`). Shipping 크래시 없음, 조용한 무시 없음.
- **목표가 아닌 것**: ARIA/WCAG·screen reader, bundled key icon, 비-Reci button hint 필터링, button hint Reci opt-out, style preset/theme, CommonUI lifecycle 대체·BP 자동 생성/수정, virtualized list, legacy shim.

---

## Known deviations

- **Public surface (원칙 15)**: coordinator의 pointer·wheel routing(hit-path target, hover isolation, 클릭 취소 drag/capture loss, control 위 wheel)에는 automation test가 없습니다. Slate가 harness의 `SVirtualWindow`를 hit-test하지 않으므로 [Operations.md](Operations.md#2-수동-qa-pie)로 수동 검증합니다.

### 데모 (`/ReciCommonUI/Demo/DemoMap`)

`WBP_DemoComposer` → `WBP_DemoScreen`(6개 탭: **Lists** 값 조절·단축키 / **Choices** 드롭다운·키바인딩 / **Carousel** 루핑·스케일 / **Grid** Multi Tile Box / **Modal** `WBP_DemoConfirmModal` / **Two-Level** 부모·자식 캐러셀).
