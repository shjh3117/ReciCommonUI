# 입력 라우팅 · 스틱 · 포인터 · Focus 배치

> **문서 체계**: [Docs 허브](../README.md) · [설계 허브 (`DESIGN.md`)](DESIGN.md) · **입력 라우팅 (`InputRouting.md`)** · [컨트롤 동작](Controls.md) · [확장 · 보고](Extending.md)

이 문서는 Reci Common UI의 **입력 전처리기 우선순위, 아날로그 스틱, 포인터/터치, Screen Input, Raw Key Capture, `UReciActivatableWidget` 포커스 유지 규칙**을 정의합니다.

---

## 입력 라우팅 우선순위

```mermaid
flowchart TD
  In["입력 도착 (Local User / Active Layer)"] --> Mode{"Input Mode가 Menu 또는 All?"}
  Mode -->|No: Game| Stock["Stock Path (CommonUI / Slate / Enhanced Input)"]
  Mode -->|Yes| Raw{"Text Field 또는 선택 중인 Key Selector에 Focus?"}
  Raw -->|Yes| Stock
  Raw -->|No| Guard{"Reci layer에서 장치 변경으로 Focus 이동한 key-down\n또는 Non-dominant stick key?"}
  Guard -->|Yes| Absorb["Consume (repeat·release 포함, 전달 안 함)"]
  Guard -->|No| Popup{"열린 Popup 있음?"}
  Popup -->|Yes| PopupHandle["Popup Back 닫기 → Popup 안 Reci List"]
  PopupHandle -->|미처리| Stock
  Popup -->|No| Screen["가장 안쪽 등록 Screen부터:\n1. Key Capture → 2. Screen Action (Is Modal에서 체인 종료)"]
  Screen -->|미처리| Ctrl["Focus된 Reci Control"]
  Ctrl -->|미처리| Stock
```

### 기본 규칙

- **격리**: routing은 local user와 active layer별로 이루어집니다. screen push·pop 또는 focus 이동 뒤에 command가 두 번째 action으로 bubble할 수 없습니다.
- **Repeat & Key-up**:
  - Reci는 자신이 받은 press의 repeat를, handler가 여전히 그것을 받든 말든 consume합니다.
  - Accept와 Back의 repeat는 Reci가 press를 받았거나 press가 Reci layer에서 일어났을 때 release까지 막힙니다. direction은 repeat해도 됩니다.
  - key-up은 Reci가 그 key-down을 받았을 때, 또는 focus가 이동한 뒤 Reci layer에서 stock path가 받은 Accept·Back을 release할 때 삼켜집니다.
- **Input mode**: key와 stick routing(popup Back, screen input, focus된 control)은 Menu binding이 발동하는 CommonUI의 `Menu` 또는 `All` input mode에서만 실행됩니다. `Game`에서는 모든 것이 stock path와 게임의 Enhanced Input으로 갑니다.
- **Raw input**:
  - text field나 선택 중인 key selector가 focus를 가진 동안 Reci는 popup Back을 포함한 모든 key, stick, pointer press에서 비켜섭니다.
  - 선택 중이 아닌 focus된 key selector는 Accept를 받고 direction은 Slate에 맡기며, 이를 둘러싼 Reci control보다 먼저 처리합니다.
- **장치 변경 & 힌트 공간**: device를 바꾸며 focus를 옮기는 Reci layer의 key-down은 그 repeat와 release까지 함께 consume됩니다. key hint 공간은 숨겨진 동안에도 예약된 채로 남습니다.
- **Navigation config**: popup 닫기와 held-key 검사는 player의 navigation config를 씁니다.

---

## Sticks

- **Deflection 소유권**:
  - stick은 focus된 Reci control을 Slate의 analog navigation처럼 player의 navigation config(threshold, repeat timing)에 따라 step하며, deflection마다 owner는 하나입니다.
  - 첫 step을 받은 control은 axis가 threshold 안으로 돌아오거나, 방향을 틀거나, (`Stick Dominant Axis`에서) stick의 direction이 아니게 될 때까지 이후의 step을 모두 받습니다.
  - 거절된 deflection은 통째로 Slate로 가므로 stick으로 list 끝에서 list를 벗어날 수 있습니다.
  - Reci는 config의 repeat state를 건드리지 않고 첫 step을 읽으며, Reci가 설치하는 config는 몇 번을 묻든 각 stick 값에 한 번만 답하므로 거절된 step도 Slate에 닿습니다.
- **Stick Dominant Axis**:
  - Unity uGUI의 `StandaloneInputModule`을 Slate의 threshold와 timing으로 따릅니다.
  - stick은 Slate, focus된 control, screen key 모두에 대해 한 번에 한 direction으로만 움직이며, threshold를 넘은 뒤 더 많이 민 axis를 따릅니다.
  - 유지하면 repeat마다 그때 더 많이 민 axis를 따라 repeat합니다. 첫 repeat는 마지막 이동과 90도 이내일 때만 repeat delay만큼 기다리고, 90도 이상 틀면 repeat rate로 움직이며, 중립으로 돌아오면 처음부터 다시 시작합니다.
  - device는 한 poll의 axis들을 순서대로 보내므로(XInput에서는 X가 먼저), 한 poll에서 도달한 대각선은 X를 따라 먼저 움직일 수 있습니다.
  - 꺼져 있을 때와 Slate의 config 아래에서는 각 axis가 따로 navigate합니다.
- **Screen action의 stick-direction key**:
  - 플랫폼의 stick-direction key(`Gamepad Left Stick Up` 등)는 axis별로 dead zone을 넘으면 눌리고 button처럼 repeat됩니다(기본값 Initial Button Repeat Delay 0.2초, Button Repeat Delay 0.1초).
  - `Stick Dominant Axis`에서는 direction이 stick의 direction이 아닌 key가 Reci layer에서 repeat·release를 포함해 아무 데도 가지 않다가, stick의 direction이 되면 다음 repeat가 press로 도착합니다. 눌린 채로 stick의 direction이 아니게 된 key는 repeat가 consume됩니다. Reci layer 밖에서는 press가 그대로 진행됩니다.
- **Screen 매핑 direction 우선**:
  - screen이 그 direction의 press를 쥐고 있는 동안, 또는 stick이 screen이 map한 direction으로 threshold를 넘었으나 그 key가 아직 도착하지 않았거나 붙잡혀 있는 동안에는 stick이 focus를 옮기지 않습니다.
  - 어떤 screen도 받지 않는 direction은 그대로 진행합니다(key는 focus된 navigation·CommonUI로, deflection은 focus된 control·Slate로).

---

## 포인터와 터치

- **대상 분리 & 포커스 비침범**:
  - pointer activation은 hit target에, key activation은 focus나 command target에 속합니다.
  - hover, pointer가 list를 떠나는 것, list 위에서의 wheel 회전은 절대 focus를 가져가지 않습니다.
  - 이미 keyboard focus를 가진 list만 그 focus를 driven item으로 되돌립니다.
  - list로 돌아오는 focus는 driven item에 도달하며(`Reset Last Focused Item On Focus Return`이 켜져 있으면 첫 번째 enabled entry에), 명시적으로 요청된 item을 다른 곳으로 돌리지 않습니다.
- **Click / Tap & 멀티터치**: click이나 tap은 유효한 release에서 완료되며, 인식된 drag나 capture loss는 이를 취소합니다. 두 번째 손가락은 gesture를 넘겨받을 수 없습니다.
- **Carousel 클릭**: 옆 item을 click하면 그 item을 centring하고 select합니다. centred item을 click할 때만 confirm합니다.
- **교차축 Drag (`On Navigation Input`)**:
  - `Reci Scroll Box`의 axis를 가로지르는 drag는 `Drag Trigger Distance`를 넘을 때 한 번, direction으로서 `On Navigation Input`에 도달합니다.
  - 이 drag는 시작된 entry에 속하며, 그 entry는 먼저 driven item이 됩니다(`Focus On Navigation`이 켜져 있으면 focus도 받음). 옆 carousel card 위에서는 card를 centring하기만 합니다.
  - interactable entry가 아닌 곳에서 시작하면 broadcast되지 않고 아무것도 움직이지 않습니다.
  - 이 drag는 절대 scroll하거나 click하지 않으며 box가 release까지 붙잡습니다. axis를 따르는 drag는 focus를 driven item으로 되돌리고 scroll합니다.
  - handler가 bind된 동안, `Reci Vertical Box`나 `Reci Horizontal Box` 안의 list는 cross-axis direction을 Slate에 넘기지 않습니다.
- **Nested control**: entry에 nested된 control(stepper의 −/+, dropdown field, key selector)에 대한 press는 그 control의 것입니다. entry는 자기 자신에 대한 press에서만 drag하고 click합니다.

---

## Screen Input · Raw Key Capture · Modality

### Screen Action (`IReciScreenInput`)

stock routing이 전달할 수 없는 것(다른 widget이 focus를 가진 동안 list를 drive하는 direction, key-down 시점으로 시간을 재는 press)에만 씁니다.

- **등록**: `IReciScreenInput`을 구현하고 activation 때 `RegisterScreenInput`, deactivation 때 `UnregisterScreenInput`을 호출합니다. interface 없는 widget은 무시·보고되며, 구현 후 activation 다음 tick까지 미등록한 screen은 보고됩니다(development build).
- **전달**: screen Input Mapping의 action들은 mapping 순서대로, focus된 navigation보다 먼저, key-down과 screen이 받은 repeat마다 key-down time과 함께 `HandleReciScreenAction`에 도착합니다(player에게 적용된 mapping 기준). trigger와 modifier는 적용되지 않으며 등록 시 매핑·액션마다 한 번 경고합니다.
- **Suspend**: `IsReciScreenActionSuspended`가 `true`이면 그 action은 건너뜁니다(key는 focus·CommonUI로 계속 가고, hint 미계산, event-time resolver 미호출). hint가 나머지 모든 action을 가져간 것으로 세므로 `HandleReciScreenAction`은 그 모든 action에 `true`를 반환합니다.
- **수신 조건**: activated + 보임 + enabled + 자신이나 내부에 focus 보유 + focus된 widget이 CommonUI active root 내부 + input mode가 `Menu` 또는 `All`. 해당 user의 popup이 열려 있거나 raw-input widget에 focus가 있으면 절대 받지 않습니다.
- **중첩 체인**: focus를 쥔 nested 등록 screen들은 가장 안쪽부터(capture → action → 바깥 screen) 제공받으며, focus에서 바깥으로 가며 처음 만나는 `Is Modal` activatable에서 chain이 끝납니다.
- **소비 효과**: 처리된 key는 Reci preprocessor에서 멈춥니다(Enhanced Input event 미발동, Bound Action Bar 미표시 → hint line 사용, [DESIGN.md 원칙 13](DESIGN.md#원칙) 적용).
- **Event time seam**: `FReciInputFocusCoordinator::SetEventTimeResolver`는 device key time을 공급하며 screen action에 제공되는 key-down·repeat마다 한 번 호출됩니다(호출 조건과 미호출 consume 목록은 해당 헤더 참고).

### Raw Key Capture (key-binding editor)

- `IsCapturingReciScreenKeys`가 `true`인 동안 `HandleReciScreenKey`가 screen action과 focus navigation보다 먼저 각 key를 받습니다(열린 popup의 Back은 여전히 최우선).
- hint는 capture 중인 screen을 모든 key를 받는 것으로 다룹니다. stick은 focus를 옮기지 않으며 그 direction key는 capture에 닿습니다.
- capture 종료 시점은 screen이 정하며, nested capture layer(active 동안 등록하는 activatable)를 쓰면 수명이 명확해지고 가장 안쪽이라 최우선 수신합니다.
- `IsKeyMappedToAction`은 key가 그 player의 어떤 action에 속하는지를 알려 줍니다.

### Dialog Modality & Active Root

- dialog를 자기 stack(`ModalStack`)에 push하거나 `Is Modal`로 nest하면 CommonUI가 아래 screen의 binding을 멈춥니다. Reci에는 별도 dialog modality가 없으며, Reci의 popup layer는 non-activatable popup용입니다.
- screen input은 CommonUI binding처럼 `Is Modal`을 따릅니다. focus가 active root(해당 player의 입력을 받는 유일한 root) 밖에 있거나 nested `Is Modal` widget 안에서 누른 key는 바깥 screen으로 가지 않습니다. `Is Modal`이 아닌 nested dialog는 자신이 거절한 key를 screen에 남깁니다.
- 새 root는 paint된 뒤에 active가 되므로 자신이 root인 screen은 첫 프레임 전에는 screen input을 받지 않습니다. `Set Is Activatable Tree Enabled`가 꺼져 있으면 active root도 screen input도 없습니다.

### Persistent CommonUI Binding

- 모든 dialog 아래에서도 동작해야 하는 key(볼륨 등)는 CommonUI의 persistent binding(`Is Persistent Binding` 또는 `bIsPersistent`를 준 `RegisterUIActionBinding`)을 씁니다.
- activation을 무시하지만, action bar에 표시되지 않는 한(`bDisplayInActionBar`: `FBindUIActionArgs` 켜짐, button 꺼짐) 자기 widget과 상위 모든 widget이 보이고 enabled이며 각 switcher의 active child인 동안에만 발동합니다. 어떤 dialog도 가리지 않는 layout에 둡니다.
- Reci와 focus된 widget이 거절한 뒤에야 key를 봅니다. Menu mode에서 CommonUI는 미처리 key를 처리된 것으로 다루므로 어떤 screen도 소유하지 않는 mapping context만으로는 Enhanced Input에 닿지 않습니다.

---

## Focus 배치 (`ReciActivatableWidget`)

screen이 activate되거나 위 layer가 닫히거나 **input method가 바뀔 때마다**(게임패드 뒤 마우스 이동 포함) CommonUI는 가장 leaf 쪽 active activatable의 `Get Desired Focus Target`을 묻습니다.

- **기본 사용**: Screen과 dialog는 `UReciActivatableWidget`을 상속하고 Class Defaults > Interaction > **Desired Focus Widget**(예: `Reci List`나 button)으로 첫 focus를 정합니다(동적 target이 필요하면 `Get Desired Focus Target`을 override할 수도 있습니다).
- **포커스 유지**: `UReciActivatableWidget`은 자기 소속(nested activatable의 것이 아닌)의 보이고 enabled인 control이 이미 focus를 쥐고 있으면 그 focus된 `UWidget`을 반환해 focus를 그 자리에 둡니다.
- **지연 focus 요청 취소**: 이미 focus된 widget에 `SetFocus`를 부를 때 `UWidget::SetUserFocus`가 남기는 지연 focus 요청은 input method 변경 직후 취소해 같은 프레임의 click을 되돌리지 않습니다.
- **복합 Slate child 보호**: `UEditableTextBox` 안의 `SEditableText`처럼 별도 `UWidget`이 없는 복합 Slate child에 한해 `None`을 반환해 편집 상태를 깨지 않습니다.
- **Fallback & 복원**: 그 밖에는 `BP_GetDesiredFocusTarget` 또는 `Desired Focus Widget`을 반환합니다. `Auto Restore Focus`가 켜져 있으면 CommonUI가 cache한 target이 먼저입니다. layer는 choice를 유지하고 retained screen은 Blueprint lifecycle을 유지합니다.
