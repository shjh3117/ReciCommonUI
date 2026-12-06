[English](https://github.com/shjh3117/ReciCommonUI/wiki/Feature-Specification) · 한국어

## Overview

플러그인 소스(버전 0.1.0, Unreal Engine 5.8, 베타) 기준의 기능 명세입니다. 이름은 에디터 DisplayName을, 기본값은 헤더의 기본값을 따릅니다. 설정과 조립 순서는 [가이드](Guide.ko.md)를 참고하세요.

| 모듈 | 종류 | 역할 | 의존 플러그인 |
| --- | --- | --- | --- |
| `ReciCommonUI` | Runtime | 입력 조정 레이어, Enhanced Input 내비게이션, 리스트·스크롤·버튼·키 힌트·드롭다운·모션 | CommonUI, Enhanced Input |
| `ReciCommonUIWidgets` | Runtime | 프레젠테이션 위젯 (Carousel Scroll Box, Advanced List, Two Level List Base) | `ReciCommonUI` |

`ReciCommonUIWidgets`는 코어의 Public API만 사용합니다. 코어의 Private 헤더는 테스트에서만 참조합니다.

---

## 입력 조정 레이어 (InputFocusCoordinator)

`FReciInputFocusCoordinator`는 프로세스 전역에 하나만 존재하며, Slate 입력 전처리기로 키·휠·포인터 입력의 목적지를 정합니다.

### 설치와 해제

- 전처리기는 두 개입니다. 하나는 라우팅을 수행하고, 다른 하나는 CommonInput보다 앞서 키 누름 시점의 사용자별 포커스만 기록합니다.
- Reci 컨트롤·화면·팝업이 처음 등록될 때 설치됩니다. 등록된 것이 없으면 입력에 아무 작업도 하지 않습니다.
- 눌려 있는 키, 포인터 캡처, 스틱 편향처럼 뒤따르는 입력을 같은 곳으로 보내야 하는 상태가 끝난 뒤 입력 사이의 Tick에서 해제됩니다.

### 키 라우팅 순서

키를 누르는 시점마다 목적지를 한 번 정하며, 순서는 다음과 같습니다.

| 순서 | 처리자 | 조건 |
| --- | --- | --- |
| 1 | 열린 팝업 | Back 키이고 사용자에게 열린 팝업이 있으면 최상위 팝업을 닫습니다. 한 번에 한 겹씩 닫습니다. |
| 2 | 화면의 키 캡처 | `Handle Reci Screen Key`. `Is Capturing Reci Screen Keys`가 true일 때만 호출됩니다. |
| 3 | 화면의 액션 | 화면의 Input Mapping 액션 중 누른 키가 매핑된 것. `Handle Reci Screen Action`. |
| 4 | 포커스된 Reci 컨트롤 | `IReciInputFocusTarget`의 방향 이동과 Accept. |
| 5 | 기본 입력 경로 | Reci가 처리하지 않으면 false를 반환해 CommonUI·Slate가 처리합니다. |

- 2·3번은 등록된 화면마다 순서대로 호출됩니다(키 캡처 → 액션). 화면은 안쪽(포커스에 가까운 쪽)부터 호출됩니다.
- 포커스 경로에서 안쪽으로부터 처음 만나는 Is Modal 활성 위젯이 화면 체인의 끝입니다. 그 위젯은 포함되고, 바깥 화면은 호출되지 않습니다.
- 열린 팝업이 있으면 화면 입력은 호출되지 않습니다.
- 화면이 일시 중단한 액션(`Is Reci Screen Action Suspended`)에는 키가 전달되지 않습니다.

### 라우팅에서 제외되는 경우

| 상황 | 동작 |
| --- | --- |
| CommonUI의 입력 모드가 Game | 키와 스틱을 라우팅하지 않고 기본 경로로 보냅니다. Menu 또는 All일 때만 라우팅합니다. |
| 텍스트 필드, 선택 중인 키 셀렉터 | 키를 그대로 위젯에 전달합니다. Escape·Back도 마찬가지이며 팝업은 열린 채 유지됩니다. |
| 키가 입력 장치를 바꿔 포커스가 이동한 키 입력 | Reci 레이어 안에서는 어디에도 전달하지 않고 소비합니다. 새 포커스에 동작하지 않도록 반복과 키 뗌도 소비합니다. |
| Stick Dominant Axis에서 스틱의 방향이 아닌 방향키 | Reci 레이어 안에서는 소비하고, 바깥에서는 기본 경로로 보냅니다. |
| 선택 중이 아닌 키 셀렉터에 포커스 | Accept는 키 셀렉터가 선택을 시작하는 데 쓰고, 방향키는 Reci 컨트롤이 아니라 Slate 내비게이션이 처리합니다. |

### 반복과 키 뗌

- 반복 입력은 그 누름을 처리한 쪽으로 갑니다. 처리자가 그 사이에 다른 화면을 열어도 마찬가지입니다.
- Reci가 처리한 키의 반복과 키 뗌은 소비됩니다. 기본 경로로 보낸 키의 키 뗌은 통과합니다.
- Reci가 처리한 Accept와 Back의 반복은 어느 처리자에게도 가지 않아, 한 번 누름이 한 번만 확정됩니다.
- Reci 레이어 안에서 기본 경로가 처리한 Accept·Back은 반복을 막습니다(기본 버튼은 반복마다 클릭하기 때문입니다). 누른 뒤 포커스가 옮겨졌다면 키 뗌도 소비합니다.
- 화면 액션은 그 누름을 받은 화면에만 반복을 전달하며, Accept와 Back은 반복을 받지 않습니다.

### 스틱

- 스틱 방향은 `Gamepad Left Stick Up` 같은 방향키로 화면에 전달됩니다. 장치의 데드존을 넘으면 눌린 것으로 보고, 플랫폼의 버튼 반복 주기로 반복됩니다.
- 화면 액션이 처리 중인 스틱 방향키가 눌려 있는 동안 스틱은 포커스를 움직이지 않습니다. 화면이 처리하지 않은 방향은 포커스된 컨트롤과 CommonUI로 갑니다.
- 키 캡처 중인 화면이 있으면 그 플레이어의 스틱은 포커스를 움직이지 않고, 방향키는 `Handle Reci Screen Key`로 전달됩니다.
- 스틱 값은 포커스된 Reci 컨트롤이 단계 이동으로 처리하거나, 화면이 해당 방향을 소유하는 동안 보류하거나, Slate로 넘깁니다.

### 휠과 포인터

- 휠은 커서 아래의 Reci 컨트롤이 우선 받고, 없으면 포커스된 컨트롤이 받습니다.
- 포인터 누름은 왼쪽 마우스 버튼과 터치만 처리합니다. 컨트롤은 한 번에 드래그 하나만 소유하며, 이미 캡처 중이면 두 번째 터치는 대체하지 못합니다.
- 키 셀렉터가 선택 중이면 마우스 버튼을 키로 받도록 라우팅하지 않습니다.
- 활성 레이어의 히트 테스트, 포인터 이동 필터링, 포인터 캡처, 호버 통지는 코디네이터가 맡고 컨트롤은 자기 동작만 구현합니다.
- Reci 컨트롤이 키·스틱 단계·휠을 처리하거나 드래그를 시작한 뒤, 그리고 포인터가 컨트롤을 벗어날 때 포커스를 가진 컨트롤은 포커스를 Driven Item으로 되돌립니다.

### 등록 API

| 함수 | 호출하는 쪽 | 의미 |
| --- | --- | --- |
| `RegisterTarget` / `UnregisterTarget` | Reci Scroll Box, Reci List Layout Box, Reci Two Level List Base | `IReciInputFocusTarget`을 등록합니다. 생성 시 등록하고 파괴 또는 Slate 리소스 해제 시 해제합니다. |
| `RegisterScreenInput` / `UnregisterScreenInput` | `Reci Screen Input Library`를 통해 화면이 호출 | `IReciScreenInput`을 구현한 화면을 화면 입력 체인에 넣습니다. |
| `RegisterOpenPopup` / `UnregisterOpenPopup` | Reci Dropdown Base | 열린 팝업을 사용자의 최상위 입력 레이어로 등록합니다. 열려 있는 동안 Back은 팝업을 닫고, 화면 입력은 중단되며, 팝업 안의 Reci 컨트롤만 포커스 입력을 받습니다. |
| `AddKeyRoutingListener` / `RemoveKeyRoutingListener` | Reci Focus Style Button Base, Reci Mapped Key Text | 키 라우팅 변경을 구독합니다. |
| `SetEventTimeResolver` | 입력 타이밍 플러그인 | 키 시각을 외부에서 공급하는 이음새입니다. |

- Reci 컨트롤이 등록되는 조건은 다음과 같습니다. Reci List Layout Box는 호스팅된 리스트가 있고 라우팅이 켜져 있으며 스크롤 박스(뷰포트)에 붙어 있지 않을 때, Reci Scroll Box는 레이아웃 박스를 담고 있고 라우팅이 켜져 있을 때 등록됩니다. 디자인 타임에는 등록하지 않습니다.
- 컨트롤이 등록되어 있어도, 열린 팝업 아래에 있는 컨트롤은 포커스 입력을 받지 않습니다.

### 키 힌트용 라우팅 정보

- `IsKeyTakenBefore`는 어떤 키를 그보다 앞선 처리자가 가져가는지 알려주어 힌트가 그 키를 빼게 합니다. 앞선 처리자의 순서는 텍스트 필드·키 셀렉터 → 열린 팝업의 Back → 키 캡처 중인 화면 → 일시 중단되지 않은 화면 액션 → (Stock 단계에서) 위젯이 포커스를 가진 동안의 Accept와 방향키입니다.
- `OnKeyRoutingChanged`는 사용자별로 프레임당 최대 한 번 방송됩니다. 포커스, 열린 팝업, 원시 입력, 입력 모드, 포커스 경로의 화면이 바뀔 때, 화면의 캡처나 일시 중단 액션이 바뀔 때, 포커스를 둘러싼 활성 위젯이 CommonUI의 Active Root에 들어오거나 나갈 때입니다.
- 키 매핑이나 입력 방식(Input Method) 변경은 방송하지 않습니다. 키 텍스트가 이미 스스로 갱신합니다.
- 구독자가 없으면 아무것도 검사하지 않습니다.

### 이벤트 시각 리졸버

- `SetEventTimeResolver`로 설정한 리졸버의 결과가 `Handle Reci Screen Action`의 `TimestampSeconds`로 전달됩니다. 설정하지 않으면 Slate가 키를 받은 시각이 전달됩니다.
- 리졸버는 키 누름 또는 반복마다 최대 한 번, 첫 `Handle Reci Screen Action` 직전에 게임 스레드에서 호출되며, 그 이벤트로 호출된 모든 액션이 같은 시각을 받습니다.
- 리졸버 없이 Reci가 소비하는 키가 있으므로(키 캡처가 처리한 키, 포커스 컨트롤의 이동 등), 장치 시각을 한 번만 내주는 타이밍 플러그인은 아무도 가져가지 않은 시각을 스스로 만료시켜야 합니다.

---

## Enhanced Input 내비게이션

### Reci UI Input Data

CommonUI의 Input Data를 확장해 UI 입력 액션을 한 에셋에 모읍니다. Blueprint 서브클래스를 만들어 Project Settings > Game > Common Input Settings의 Input Data로 지정하고 Enable Enhanced Input Support를 켭니다.

| 속성 | 설명 |
| --- | --- |
| Navigation Up / Down / Left / Right Action | 활성 디지털 키가 Slate에서 해당 방향으로 내비게이션하는 Enhanced Input 액션 |
| Mapped Keys Replace Default Keys (기본 켜짐) | 이 Input Data의 액션(방향 액션, CommonUI의 Click·Back 액션)이 어떤 장치(게임패드 또는 키보드)의 키를 매핑하면, 그 장치에서 같은 방향·Accept·Back에 대한 Slate의 기본 키는 동작하지 않습니다. 마우스 버튼과 터치는 내비게이션 키로 간주하지 않습니다. |

- 상위 클래스의 Enhanced Input Click Action과 Back Action도 함께 사용합니다.
- 플레이어에게 적용된 Mapping Context에서 방향 액션에 매핑된 키는 그 방향으로 포커스를 움직이고, Click·Back 액션에 매핑된 키는 Accept·Back으로 동작합니다.
- Slate의 아날로그 스틱 입력은 그대로 처리됩니다.
- 각 로컬 플레이어의 Slate 내비게이션 설정을 대체하므로, Reci 컨트롤이 없는 화면에도 적용됩니다.
- 다른 Input Data를 쓰면 Reci는 아무것도 따르지 않습니다. Click과 Back도 포함됩니다.
- 로컬 플레이어가 생성될 때 읽습니다.

### Reci Enhanced Input Navigation Subsystem

- 로컬 플레이어 서브시스템이며, 플레이어의 Slate 내비게이션 설정을 Enhanced Input 매핑을 반영하는 설정으로 감싸 교체하고, 종료 시 원래대로 복원합니다.
- 다음 조건일 때만 생성됩니다. Reci UI Input Data가 Input Data로 지정되어 있고 CommonUI의 Enhanced Input 지원이 켜져 있거나, Tab Navigation이 꺼져 있을 때입니다. 기본 Input Data에 설정이 기본값이면 생성되지 않으며 어떤 플레이어의 내비게이션 설정도 건드리지 않습니다.
- Reci UI Input Data를 쓰는데 Enhanced Input 지원이 꺼져 있으면, 그 필드가 숨겨지고 무시된다는 경고를 한 번 출력합니다.
- 컨트롤 매핑이 다시 만들어질 때, 컨트롤러 ID가 바뀔 때, Slate 사용자가 등록될 때 매핑을 다시 읽습니다.

### Reci Common UI 설정

Project Settings > Plugins > Reci Common UI입니다. 모든 값은 로컬 플레이어가 생성될 때 읽습니다.

| 설정 | 기본값 | 설명 |
| --- | --- | --- |
| Tab Navigation | 켜짐 | Tab과 Shift+Tab이 다음·이전 위젯으로 포커스를 옮깁니다. 끄면 모든 플레이어와 화면에 적용되며 W3C APG 키보드 관행에서 벗어납니다. |
| Stick Dominant Axis | 켜짐 | 스틱은 한 번에 한 방향으로만 움직입니다. 탐색 임계값을 넘은 축 중 더 크게 밀린 축으로 이동하고, 누르고 있으면 반복 시점마다 더 큰 축으로 이동합니다. 스틱 방향키는 그 방향이 스틱의 우세 방향일 때만 화면이나 컨트롤에 전달됩니다. Reci가 플레이어의 내비게이션 설정을 대체할 때 적용되며, 끄면 Slate처럼 축마다 독립적으로 이동합니다. |
| Default Motion Scale | 1.0 (0~1) | 플레이어가 값을 지정하지 않았을 때의 모션 스케일입니다. |

---

## 화면 입력 (Reci Screen Input)

CommonUI의 기본 경로로는 포커스보다 먼저 처리할 수 없는 화면 단위 키를 위한 선택 기능입니다.

### 인터페이스

화면 위젯(`CommonActivatableWidget`)이 `IReciScreenInput`을 구현하고, 활성화 시 `Register Screen Input`을 호출합니다.

| 함수 | 설명 |
| --- | --- |
| `Handle Reci Screen Action(Action, bIsRepeat, TimestampSeconds)` | 화면 Input Mapping의 액션 중 눌린 키가 매핑된 것이 전달됩니다. 처리했으면 true를 반환합니다. |
| `Is Reci Screen Action Suspended(Action)` | 화면의 상태에 따라 액션을 일시 중단합니다. true이면 그 액션에는 키가 전달되지 않고 키 힌트도 그 키를 가져간 것으로 세지 않습니다. 구현하지 않으면 false입니다. |
| `Handle Reci Screen Key(Key, bIsRepeat)` | 키 바인딩 편집기 같은 화면을 위한 모든 키 캡처입니다. `Is Capturing Reci Screen Keys`가 true인 동안에만 true 반환이 유효합니다. |
| `Is Capturing Reci Screen Keys` | true인 동안 모든 키를 `Handle Reci Screen Key`로 받습니다. 그 플레이어의 스틱은 포커스를 움직이지 않습니다. |

### 동작 규칙

- 액션은 화면의 Input Mapping(활성 동안 적용되는 CommonActivatableWidget의 매핑 컨텍스트)에서 옵니다. 그래서 플레이어의 키 바인딩을 따르고 키 힌트가 같은 액션을 보여줄 수 있습니다.
- 트리거와 모디파이어는 적용되지 않습니다. 액션은 키를 누를 때와 반복마다 도착합니다. 등록 시 화면의 Input Mapping에서 트리거나 모디파이어가 있는 매핑·액션마다 경고를 한 번 출력합니다.
- 화면은 활성화되고 보이며 활성 상태이고 사용자의 것이어야 하고, 포커스가 화면 안(또는 화면 자체)에 있으며 CommonUI의 Active Root 안에 있어야 합니다. 입력 모드는 Menu 또는 All이어야 하고, 사용자의 Reci 팝업이 열려 있지 않아야 합니다.
- 중첩된 화면은 안쪽부터 호출되고, 첫 Is Modal 활성 위젯에서 끝납니다. 다이얼로그를 열 때 바깥 화면을 조용히 하려면 다이얼로그를 Is Modal로 둡니다.
- 키 힌트는 일시 중단되지 않은 액션을 키를 가져가는 것으로 세므로, 그런 액션은 모두 true를 반환해야 합니다. 단, 버튼의 Triggering Input Action이기도 한 액션은 버튼에게 맡깁니다.
- 인터페이스를 구현했지만 활성화 후 틱까지 등록하지 않은 화면은 클래스당 한 번 보고합니다(개발 빌드).
- 키 힌트는 키 캡처 중인 화면을 모든 키를 가져가는 것으로, 그 밖의 화면은 이 단계에서 아무 키도 가져가지 않는 것으로 취급합니다.

### 라이브러리 (Reci Screen Input Library)

| 함수 | 설명 |
| --- | --- |
| `Register Screen Input(Screen)` | 화면을 등록합니다. null이거나 인터페이스가 없으면 경고를 한 번 출력하고 무시합니다. 클래스당 한 번 Input Mapping의 트리거·모디파이어와 도달성 점검 결과를 보고합니다. |
| `Unregister Screen Input(Screen)` | 화면을 해제합니다. |
| `Check Screen Reachability(Screen)` | 방향키를 받는 화면의 모든 컨트롤과 액션이 키보드와 게임패드에 각자의 힌트가 있는 키로 닿는지 점검합니다. |

`Check Screen Reachability`의 결과 구조체 `Reci Screen Reachability`는 다음을 담습니다.

| 필드 | 설명 |
| --- | --- |
| Takes Directional Keys | 화면의 Input Mapping에 방향 이동 키 또는 스틱 방향키가 있는지. false이면 점검하지 않고 나머지는 비어 있습니다. |
| Controls Without Key | 화면의 CommonUI 버튼 중 (Reci 리스트와 중첩 활성 위젯 바깥) 키보드·게임패드에 자기 키가 없거나 그 키를 보여줄 위젯(`InputActionWidget`)이 없는 것 |
| Actions Missing Device | 키보드 키 또는 게임패드 키가 없는 Input Mapping 액션 |
| Actions Without Hint | 화면의 어떤 Reci Mapped Key Text도 보여주지 않는 액션 |

리스트 항목이나 항목 안 컨트롤에 어떤 화면 액션으로 닿는지는 볼 수 없으므로 수동 점검이 필요합니다.

### Is Key Mapped To Action (Reci Common UI Blueprint Library)

`Is Key Mapped To Action(SourceWidget, Action, Key)`는 키가 위젯 소유 플레이어의 그 시점 적용 중인 Mapping Context에서 액션의 키인지 알려줍니다. 원시 키를 캡처하는 화면이 키 이름을 쓰지 않고 액션의 키를 알아볼 때 씁니다.

---

## Reci Activatable Widget

화면과 다이얼로그의 기본 클래스입니다. `CommonActivatableWidget`을 확장합니다.

- 입력 방식이 바뀌어도 화면 안의 포커스를 유지합니다. 시작 포커스는 Class Defaults > Interaction > Desired Focus Widget(또는 Get Desired Focus Target)으로 지정하며, 포커스를 유지하기 위한 오버라이드는 필요하지 않습니다.
- CommonUI가 Desired Focus Target을 물을 때, 이 위젯 자신의 컨트롤(중첩된 활성 위젯의 것은 제외)이 이미 플레이어의 포커스를 가진 채 보이고 활성 상태이면 그 위젯을 반환해, 포커스가 튀거나 CommonUI의 None 타깃 경로로 빠지지 않게 합니다.
- 입력 방식 변경 이벤트를 구독하고, 이미 포커스된 위젯에 대한 중복 포커스 요청을 취소해 다른 컨트롤을 클릭했을 때 포커스가 되돌려지지 않게 합니다.
- Is Back Handler, Is Modal 같은 활성 위젯 속성은 CommonUI의 것을 그대로 씁니다.

---

## 리스트

CommonUI의 List View는 항목 안의 위젯에 포커스를 줄 수 없어서 사용하지 않습니다. Reci 리스트는 항목마다 위젯을 유지(Persistent)합니다.

### 구성

```text
일반 스크롤 : Reci Scroll Box > Reci Vertical / Horizontal / Tile Box > Reci List
캐러셀      : Reci Carousel Scroll Box > Reci Vertical / Horizontal Box > Reci List 또는 Reci Advanced List
```

| 위젯 | 역할 |
| --- | --- |
| Reci List Base | 데이터·선택·포커스 복귀 규약을 담은 추상 기반 클래스. 배치는 구체 위젯이 정합니다. |
| Reci List | 항목마다 엔트리 위젯을 만드는 리스트 소스. Blueprint로 상속하면 Reci List Panel `ItemsBox`가 필요하고, 화면에 직접 놓으면 `ItemsBox`를 스스로 만듭니다. |
| Reci List Layout Box Base | 리스트 소스 하나를 자식으로 갖는 배치 호스트. 배치와 입력을 맡습니다. |
| Reci Vertical Box / Reci Horizontal Box / Reci Tile Box | 세로·가로·타일 배치. |
| Reci List Panel | 엔트리를 담는 안정적인 패널. 배치 정책(세로·가로·타일)을 바꿔도 엔트리를 재생성하거나 재부모화하지 않습니다. |
| Reci Scroll Box | 레이아웃 박스 하나를 유일한 자식으로 갖는 스크롤 뷰포트. |

### Reci List Base

<b>속성</b>

| 속성 | 기본값 | 설명 |
| --- | --- | --- |
| Entry Widget Class | 없음 | 각 항목에 만들 위젯 클래스. `CommonActivatableWidget`에서 상속하면 안 됩니다. 엔트리 버튼이 Hold를 요구하면 보고합니다(리스트의 Accept와 Reci Scroll Box의 클릭은 Hold 없이 확정합니다). |
| Selection Mode | Single | None / Single / Multi |
| Focus On Navigation | 켜짐 | 끄면 화면의 키로 구동되는 리스트가 되며, Driven Item이 Slate 포커스와 별개로 움직입니다. |
| Show Driven Item Cursor | 켜짐 | Focus On Navigation이 꺼졌을 때, 포커스가 다른 곳에 있어도 Driven Item에 포커스 모양(키 커서)을 보입니다. |
| Selection Follows Navigation | 꺼짐 | 단일 선택 리스트에서 이동하면 자동 선택. Multi·None에는 적용되지 않습니다. |
| Confirm On Item Click | 꺼짐 | 클릭이 `On Item Confirmed`도 발생시킵니다(액션 메뉴용). 캐러셀에서는 중앙 항목의 클릭만 해당합니다. |
| Allow Pointer Hover | 켜짐 | 끄면 포인터 호버가 포커스·호버 이벤트·호버 스타일에 영향을 주지 않습니다. 클릭·드래그·키 이동은 독립적입니다. |
| Focus On Pointer Hover | 꺼짐 | 호버가 키보드·게임패드 포커스를 움직이게 합니다. |
| Clear Selection On Focus Return | 꺼짐 | 리스트를 벗어났다 돌아올 때 선택을 해제합니다. 포커스 복귀 위치는 바뀌지 않습니다. |
| Reset Last Focused Item On Focus Return | 꺼짐 | 돌아오는 포커스를 Driven Item 대신 포커스 가능한 첫 엔트리로 보냅니다. |

복귀한 포커스는 기본적으로 Driven Item으로 갑니다. 리스트는 마지막으로 포커스된 항목을 따로 기억하지 않습니다.

<b>이벤트</b>

| 이벤트 | 발생 시점 |
| --- | --- |
| On Item Selection Changed (Item, bIsSelected) | 항목의 선택 상태가 바뀔 때 |
| On Item Selected (Item) | 항목이 선택될 때만 |
| On Focused Item Changed (Item, ItemIndex) | 포커스가 다른 항목으로 가거나 리스트를 벗어날 때 |
| On Driven Item Changed (Item, ItemIndex) | 논리적 이동·중앙 정렬로 Driven Item이 바뀔 때. 포인터 호버는 발생시키지 않습니다. |
| On Item Clicked (Item, ItemIndex) | 포인터 또는 프로그램에 의한 엔트리 클릭. 선택·확정과 독립적입니다. |
| On Item Confirmed (Item, ItemIndex) | 포커스된 항목이 명시적으로 확정될 때 |
| On Navigation Input (Direction) | 이 리스트로 라우팅된 모든 상하좌우 이동 입력. 키보드·게임패드·Reci Scroll Box의 포인터 제스처가 같은 이벤트를 씁니다. |

<b>함수</b>

| 분류 | 함수 |
| --- | --- |
| 항목 | `Set List Items`, `Set Text List Items`, `Add Item`, `Insert Item`, `Remove Item`, `Remove Item At`, `Clear List Items`, `Get Item Count`, `Get Item At` |
| 설정 | `Set Selection Mode`, `Set Entry Widget Class`, `Set Allow Pointer Hover`, `Is Pointer Hover Allowed`, `Set Focus On Navigation`, `Set Show Driven Item Cursor` |
| 포커스 | `Set Focused Item`, `Set Focused Item Index`, `Get Focused Item`, `Get Focused Item Index`, `Confirm Focused Item` |
| 선택 | `Set Selected Item`, `Set Selected Item Index`, `Get Selected Item`, `Get Selected Items`, `Get Num Items Selected`, `Get Selected Item Index`, `Clear Selection` |
| 구동 | `Set Driven Item Index`, `Get Driven Item Index`, `Confirm Driven Item` |
| 호스팅 | `Get Hosted Entry Button`, `Get Hosted Focus Target` |

- `Set List Items`는 null이 아닌 항목마다 엔트리 위젯을 만들어 리스트를 교체합니다. 리스트나 그 안에 있던 소유 플레이어의 포커스는 Driven Item의 새 엔트리로, 그 엔트리가 포커스를 받을 수 없으면 리스트에 들어갈 때의 위치(첫 번째 활성 엔트리, 엔트리가 없으면 포커스 가능한 리스트 자신)로 이동합니다. 포커스가 다른 곳에 있었다면 그대로 둡니다.
- `Add Item`과 `Insert Item`은 null이 아니고 중복되지 않는 항목만 받습니다.
- `Set Text List Items`의 엔트리 클래스는 `Reci Text List Item`을 구현해야 합니다.
- `Set Entry Widget Class`는 항목 객체는 유지하고 위젯만 다시 만듭니다.
- `Confirm Driven Item`은 키를 직접 소유하는 화면이 Accept 대신 호출합니다.

### Reci List

| 속성 | 기본값 | 설명 |
| --- | --- | --- |
| Looping Entries | 꺼짐 | 항목마다 하나의 원본 객체와 인덱스를 유지하면서 표시를 반복해 끝없는 줄로 만듭니다. 항목을 설정할 때 리스트의 Reci Vertical·Horizontal Box가 엔트리를 반복(루프)하는 스크롤 박스(캐러셀)의 내용일 때만 효과가 있습니다. Reci Tile Box나 일반 Reci Scroll Box에서는 항목을 한 번씩만 보이며, 이는 보고됩니다. 각 사본은 엔트리 클래스 자체의 Focus On Hover를 따릅니다. |

- `Set Looping Entries`로 런타임에 바꿀 수 있습니다. 이미 항목이 있으면 새 형태로 다시 만듭니다. 컨트롤러가 구성하는 리스트(Two Level List)에서는 Looping Entries가 무시됩니다.
- 루프 엔트리를 위한 함수(`Ensure Loop Coverage`, `Refresh Loop Presentations`, `Get Loop Cycle Extent` 등)는 루프를 담당하는 스크롤 박스를 위한 확장 지점입니다.

### Reci Vertical Box / Reci Horizontal Box / Reci Tile Box

| 속성 | 적용 | 기본값 | 설명 |
| --- | --- | --- | --- |
| Item Spacing | 공통 | 0 | 인접한 엔트리 사이의 간격 |
| Wrap Navigation | 공통 | 꺼짐 | 끝에서 반대쪽 끝으로 이동 |
| Fill Entries | Horizontal | 꺼짐 | 가로 폭을 엔트리가 균등 분할합니다. 엔트리가 폭을 넘치지 않습니다. |
| Entry Size | Tile | 128 × 128 | 타일 하나의 크기 |
| Fixed Columns | Tile | 0 | 0이면 할당된 폭에서 열 수를 계산합니다. |
| Flow Orientation | Tile | Horizontal | Horizontal은 행 우선, Vertical은 열 우선 |

- 레이아웃 박스가 호스팅한 리스트의 배치를 소유하며, 리스트의 `ItemsBox`에 직접 설정한 Layout Settings는 대체됩니다. 이 경우 Blueprint 컴파일 경고와 런타임 1회 보고가 있습니다.
- 방향 입력이 들어오면 먼저 리스트의 `On Navigation Input`으로 방송하고, 이어서 리스트의 Driven Item을 축 방향으로 한 칸 옮깁니다(Vertical은 위·아래, Horizontal은 좌·우). 리스트 축과 교차하는 방향은 이동 대신, 방송을 받은 수신자가 있으면 처리된 입력으로 칩니다. 좌우로 값을 바꾸는 행이 이를 씁니다.
- Tile Box는 타일 중심 위치를 기준으로 방향 이동하고, Wrap Navigation이 켜져 있으면 끝에서 반대쪽으로 감깁니다.
- 포인터 이동 제스처를 방향으로 해석하는 처리도 이 클래스가 맡습니다.

### Reci Scroll Box

`UScrollBox`를 확장한 뷰포트입니다. 자식 레이아웃이 이동 구조를 소유하고, 이 뷰포트가 휠, 포인터·터치 드래그, 관성, 포커스 항목의 스크롤 인(into view)을 맡습니다. 애니메이션은 Reci Motion만 사용해 프레임 속도와 무관하며 플레이어의 모션 스케일을 따릅니다. 드래그는 모션 스케일과 관계없이 1:1로 움직입니다.

| 속성 | 기본값 | 설명 |
| --- | --- | --- |
| Drag Trigger Distance | 10 | 누름이 드래그가 되기까지 필요한 포인터 이동 |
| Wheel Scroll Amount | 32 | 휠 한 칸의 Slate 단위 이동량 |
| Navigate With Mouse Wheel | 꺼짐 | 휠로 리스트 커서를 움직이며 필요하면 스크롤합니다. |
| Scroll Motion | Exponential, Speed 14 | 휠 스크롤과 포커스 항목 스크롤 인에 쓰는 모션. 모션 스케일 0이면 목표로 바로 이동합니다. |
| Inertia Deceleration | 8 | 드래그를 놓은 뒤 미끄러짐의 지수 감쇠율(1/s). 0이면 끝에 닿을 때까지 속도를 유지합니다. 모션 스케일 0이면 미끄러지지 않습니다. |
| Minimum Inertia Speed | 5 | 이 속도 이상에서만 미끄러지고, 이 속도에서 정확히 멈춥니다(최소 0.01). |

- 엔트리 안의 버튼(스테퍼의 −/+, 드롭다운 필드)이나 키 셀렉터 위의 누름은 그 컨트롤의 것으로 봅니다.
- 이 뷰포트는 항목 강조(emphasis)를 구동하거나 루프 사본을 옮기지 않습니다. 캐러셀이 그 두 가지를 합니다.
- 다른 뷰포트가 상속해 쓸 확장 지점으로 `HandleHostedMouseWheel`, 드래그 시작·갱신·종료·취소 훅, 스크롤 갱신·정착 훅이 있습니다.
- 라우팅을 끄고(`Set Input Routing Enabled`) 포인터 입력을 직접 받는 합성 위젯을 위한 외부 드래그(`Begin / Update / End External Drag`)와 `Route External Mouse Wheel`도 제공합니다.

### 엔트리 위젯

| 클래스·인터페이스 | 설명 |
| --- | --- |
| Reci List Item (인터페이스) | `Set List Item Object(ItemObject)`를 받아 항목 데이터를 표시합니다. |
| Reci Text List Item (인터페이스) | Reci List Item을 확장하며 `Set List Item Text(ItemText)`를 추가합니다. `Set Text List Items`로 채울 때 호출됩니다. |
| Reci List Entry Emphasis (인터페이스) | `On Item Emphasis Changed(Emphasis)`. 항목 강조를 구동하는 뷰포트(캐러셀)가 0~1로 알려주며, 항목을 표시하는 모든 위젯(루프 사본 포함)이 받습니다. 그런 뷰포트 밖에서는 받지 않습니다. 강조의 모양(크기·투명도·애니메이션 시간)은 엔트리의 Widget Blueprint 몫입니다. |
| Reci Text List Item Button Base | Reci Focus Style Button Base이면서 Reci Text List Item인 버튼. 이름이 `ItemTextBlock`인 Text Block 또는 Common Text Block이 필요하며(BindWidget), 리스트가 준 텍스트로 자동 갱신합니다. |

### 리스트 컨트롤러 이음새 (`IReciListController`)

Two Level List처럼 여러 리스트를 합성하는 위젯이 리스트에 붙이는 인터페이스입니다. 컨트롤러가 붙으면 리스트는 엔트리·배치·Driven Item·포커스는 계속 소유하고, 합성 위젯 전체에 걸친 결정을 컨트롤러에 맡깁니다. 이때 리스트는 이동에 따른 자체 선택을 하지 않으며, 컨트롤러는 배치를 소유하지 않습니다.

| 함수 | 역할 |
| --- | --- |
| `SupportsEntryClass` | 리스트가 만들 수 있는 엔트리 클래스 (Reci List Item 확인 대신) |
| `InitializeEntry` | 새 엔트리에 데이터를 주는 방법 (`Set List Item Object` 대신) |
| `IsSelectionOnly` | 엔트리에 포커스를 주지 않고 Driven Item만 움직일지 |
| `ClickItem` | 리스트가 선택 모드를 적용한 뒤의 클릭 처리 |
| `DrivenItemChanged` | `Set Driven Item Index`가 호출됐을 때 |
| `ConfirmItem` | `Confirm Driven Item`·Accept를 대신해 확정 |

---

## 포커스 스타일 버튼과 키 힌트

### Reci Focus Style Button Base

`CommonButtonBase`를 확장해, 키보드·게임패드 포커스를 Common Button Style의 Hovered 상태로 표현합니다.

- 배경은 Normal Hovered / Selected Hovered, 텍스트는 Normal Hovered Text Style / Selected Hovered Text Style을 씁니다. 버튼 스타일에 일반 상태의 텍스트 스타일이 정의돼 있으면 모든 하위 Common Text Block에 자동 적용되고, 없으면 각 텍스트가 자기 스타일을 유지합니다.
- 호버·포커스·키 커서는 모두 같은 Hovered 스타일로 해석됩니다(활성 상태일 때).

| 속성 | 기본값 | 설명 |
| --- | --- | --- |
| Focus On Hover | 꺼짐 | CommonUI가 호버를 보고하면 사용자 포커스를 이 버튼으로 옮깁니다. |
| Reserve Outline For Focus | 켜짐 | 둥근 스타일의 외곽선이 포인터 호버가 아니라 키보드·게임패드 포커스를 나타냅니다. |
| Use Pointer Hover Visual | 켜짐 | 포인터 호버에 시각 스타일을 씁니다. 캐러셀처럼 선택으로 구동되는 컨트롤에서는 끕니다. |
| Hint Input Action | 없음 | 키 힌트에서 보여줄 액션. 키만 보여주고 아무것도 바인딩하지 않습니다. 화면이 버튼 대신 처리하는 키(Back 등)에 씁니다. |
| Show Triggering Action In Action Bar | 켜짐 | 버튼이 활성인 동안 Triggering Input Action을 CommonUI의 Bound Action Bar에 액션의 Action Description 이름으로 보여줍니다. |
| Max Display Scale | 1 | 1보다 크면 버튼 전체(배경·외곽선·내용)를 자기 크기로 배치한 뒤 확대해, 텍스트가 선명한 채 한 덩어리로 커집니다. |

| 함수 | 설명 |
| --- | --- |
| `Set Key Cursor Visual(bShow)` / `Is Showing Key Cursor` | 포커스 없이 포커스 모양을 보입니다. 화면의 키가 직접 구동하는 선택지 등에 씁니다. |
| `Set Display Scale(Scale)` / `Get Display Scale` | 1~Max Display Scale 사이(범위 밖은 보정)로 버튼 전체를 확대합니다. 즉시 적용되며 애니메이션하지 않습니다. 애니메이션이 필요하면 Blueprint가 `Get Motion Scale For Widget`을 읽어 따릅니다. |
| `Set Hint Input Action` | Hint Input Action을 바꿉니다. |
| `Set Use Pointer Hover Visual` | 호버 스타일을 켜고 끄며 즉시 갱신합니다. |

- Max Display Scale이 1보다 크면 초기화 시 CommonUI의 내부 루트 버튼 위에 `DisplayScaleRow`(Horizontal Box)가 삽입되고, 그 안에 Spacer, `DisplayScaleBox`(Scale Box, Stretch User Specified), Spacer가 놓입니다. 디자이너 계층에는 보이지 않고 디자이너 미리보기에는 보입니다. 값은 초기화 시점 것이 적용되며 나중에 바꿔도 추가·제거되지 않습니다.
- 버튼의 `InputActionWidget`(이름이 `InputActionWidget`인 Input Action Widget)은 Reci Mapped Key Text여야 합니다. 아니면 Blueprint 컴파일 경고가 나옵니다.
- Hide When Unmapped가 꺼져 있으면 Reci가 켜고 한 번 경고합니다. 그래서 Unmapped Text는 버튼 안에서 보이지 않습니다.

<b>버튼의 키 힌트가 정해지는 규칙</b>

CommonUI의 선택 순서(Triggering Input Action → Triggered Input Action)에 Reci가 다음을 더합니다.

1. Hint Input Action.
2. 버튼이 포커스를 가진 동안 CommonUI의 클릭 액션(Should Use Fallback Default Input Action이 켜진 경우). CommonUI는 이를 포인터 호버에 보여주지만 호버에서는 키가 동작하지 않으므로 Reci는 포커스에 맞춥니다. 포커스가 없으면 그 키를 빼되, 포커스가 옮겨 다녀도 레이아웃이 흔들리지 않도록 폭은 예약됩니다.

- 비활성 버튼과 터치 입력에는 힌트가 없습니다. 액션에 키가 없으면 아무것도 보이지 않습니다. 키는 입력 액션에서 오므로 리매핑을 따릅니다.
- CommonUI의 Hide Input Action과 Hide Input Action With Keyboard는 CommonUI 버튼과 같게 적용됩니다.
- 힌트는 라우팅 순서에서 앞선 처리자가 지금 가져가는 키를 뺍니다. 열린 팝업의 Back, 키 캡처 중인 화면(모든 키), 포커스 경로의 화면 액션(일시 중단 제외, 버튼 자신의 액션 제외), Triggering Input Action의 경우 위젯이 포커스를 가진 동안의 Accept와 방향키입니다.
- 화면이 Hint Input Action을 매핑하고 있으면 그 화면이 키를 받고 그 액션을 중단하지 않는 동안에만 보입니다.
- 버튼의 활성 위젯이 활성화되어 있지만 CommonUI의 Active Root 밖에 있으면(화면 안에 중첩된 Is Modal 다이얼로그 아래 등) 키를 보여주지 않습니다.

### Reci Mapped Key Text

플레이어의 매핑이 액션에 바인딩한 모든 키를 한 줄로 보여주는 CommonUI Action Widget입니다.

<b>표시 방식</b>

- 키는 입력 액션에서 오므로 플레이어의 키 바인딩을 따릅니다.
- 프로젝트가 CommonUI 컨트롤러 데이터를 제공하고 그 키와 장치(게임패드는 현재 게임패드 종류)에 맞는 글리프가 있으면 글리프로, 아니면 이름으로 그립니다. 이름은 인스턴스의 Key Name Overrides, 내장 짧은 이름(ESC, BS, LMB/RMB/MMB, 방향키, XInput의 A/B/X/Y·LB·MENU·D-pad·스틱 방향 등), 키의 표시 이름 순으로 정해집니다.
- 컨트롤러 데이터가 없으면 CommonUI가 게임패드 종류를 구분하지 못하므로 내장 게임패드 이름은 XInput(Xbox) 기준입니다.
- Key Name Overrides에 있는 키는 항상 이름으로 그리며 글리프를 쓰지 않습니다.

<b>속성</b>

| 속성 | 기본값 | 설명 |
| --- | --- | --- |
| Enhanced Input Action | 없음 | 대표 액션 (CommonUI Action Widget의 속성) |
| Additional Input Actions | 없음 | 대표 액션과 함께 보여줄 액션들. 이전·다음, 4방향처럼 한 힌트로 묶을 때 씁니다. |
| Key Device | Current | Current(플레이어가 쓰는 장치, 터치이면 없음) / Keyboard And Mouse / Gamepad. 고정 장치는 키 바인딩 행에 맞습니다. |
| Reserve All Device Widths | 켜짐 | 키보드·게임패드 중 가장 넓은 키(글리프 포함)의 폭을 예약해 버튼 레이아웃이 흔들리지 않게 합니다. 힌트 줄 안에서 라벨에 붙여 쓰려면 끕니다. |
| Style | 없음 | 키 이름과 구분자의 Common Text Style. 설정하면 Font·Color And Opacity·Shadow 속성 대신 이 스타일의 글꼴·색·그림자를 씁니다. |
| Key Separator | 비어 있음 | 한 액션의 키 사이 텍스트(예: `BS / ESC`) |
| Action Separator | 비어 있음 | 액션 사이 텍스트(예: `W A S D`의 공백) |
| Unmapped Text | 비어 있음 | 액션에 매핑이 없을 때 표시할 텍스트 |
| Hide When Unmapped | 꺼짐 | 매핑이 없으면 자리를 유지한 채 숨깁니다. Reci Focus Style Button의 `InputActionWidget`에서는 Reci가 켭니다. |
| Key Capture Hint | 꺼짐 | 키 캡처를 끝내는 키처럼 화면의 키 캡처가 직접 처리하는 키의 힌트 줄. 캡처 중일 때 캡처가 받는 키를 보이고 아니면 아무것도 보이지 않습니다. |
| Maximum Displayed Keys | 0 | 액션당 표시할 키 수. 0이면 모두 표시합니다. |
| Use Long Display Names | 꺼짐 | 내장 이름이 없는 키에 긴 표시 이름을 씁니다. |
| Uppercase Key Names | 켜짐 | 최종 키 이름을 대문자로 바꿉니다. |
| Padding | (6, 2) | 텍스트 안쪽 여백 |
| Minimum Reserved Height | 24 | 힌트 행의 최소 높이. 폭은 부모 Fill 슬롯과 내용을 따릅니다. |
| Justification | Center | 키 텍스트의 가로 정렬 |
| Design Time Preview Text | 비어 있음 | UMG 디자이너에서 런타임 바인딩 전에 보여줄 미리보기 텍스트 |
| Font / Color And Opacity / Shadow Offset / Shadow Color And Opacity | — | Style을 쓰지 않을 때의 외형 |

| 함수·이벤트 | 설명 |
| --- | --- |
| `Set Enhanced Input Actions(Actions)` | 액션들의 키를 순서대로 보입니다. 첫 번째가 대표 액션이 되고 나머지가 따라옵니다. |
| `Set Key Device(KeyDevice)` | 보여줄 장치를 바꿉니다. |
| `Refresh Mapped Key Text` | 활성 매핑을 다시 읽어 즉시 갱신합니다. |
| `Get Mapped Key Text` | 지금 표시될 키를 이름으로 반환합니다(글리프로 그려지는 키도 이름으로). |
| `Shows Keys` | 지금 키를 하나라도 보이는지 (숨김이 아니고 Unmapped Text도 아님) |
| `On Shows Keys Changed(bShowsKeys)` | 키를 보이기 시작하거나 멈출 때. 장치가 바뀌거나 앞선 처리자가 키를 가져갈 때 일어나며, 키 옆의 라벨을 함께 숨기는 데 씁니다. |
| `Set Key Filter` (C++) | 필터가 false를 반환하는 키를 표시에서 뺍니다. Maximum Displayed Keys를 세기 전에 적용됩니다. 필터가 있으면 텍스트 자체의 라우팅을 대체하며, 필터가 모든 키를 빼면 Hide When Unmapped와 무관하게 숨겨집니다. |

<b>힌트가 보여주는 키</b>

힌트는 지금 그 액션에 닿는 키만 보여줍니다(라우팅 순서에서 앞선 처리자가 가져가는 키는 뺍니다). 적용 대상에 따라 키가 가는 곳이 다릅니다.

| 위치 | 키가 가는 곳 |
| --- | --- |
| 힌트 줄 (CommonUI 버튼 바깥의 현재 장치용 텍스트) | 각 액션의 키는 포커스 경로에 등록된 화면이 그 액션을 매핑했다면 그 화면 액션으로, 아니면 CommonUI의 클릭 액션과 (Reci UI Input Data를 따르는 동안) 내비게이션 액션은 포커스된 위젯으로, 그 외에는 포커스된 위젯 다음의 CommonUI 바인딩으로 갑니다. 활성화됐지만 CommonUI의 Active Root 밖이면 키를 보이지 않습니다. |
| Common Bound Action Button의 Input Action Widget | 포커스된 위젯 다음의 CommonUI 바인딩 |
| Reci 버튼 | 버튼이 자기 필터를 설정합니다(`Set Key Filter`). |
| 장치가 고정된 텍스트 (키 바인딩 행)와 다른 CommonUI 버튼의 Input Action Widget | 모든 키를 보입니다. |

CommonUI 버튼(Reci Focus Style Button 등)에서는 이 위젯의 이름을 `InputActionWidget`으로 지어야 CommonUI가 버튼의 Input Action Widget으로 바인딩합니다. 독립적으로 쓸 때는 이름 제약이 없습니다.

---

## 드롭다운

### Reci Dropdown Base

Reci Focus Style Button Base를 확장한 버튼으로, Menu Anchor 안에서 Reci Dropdown Popup을 엽니다.

<b>Widget Blueprint 요구사항</b>

| 이름 | 종류 | 필수 |
| --- | --- | --- |
| `DropdownAnchor` | Menu Anchor | 필수 (일반 자식이 눈에 보이는 버튼 내용) |
| `SelectedValueText` | Text Block 또는 Common Text Block | 선택 (선택한 값을 자동으로 표시) |

<b>속성</b>

| 속성 | 설명 |
| --- | --- |
| Dropdown Popup Class | Reci Dropdown Popup에서 파생한 Widget Blueprint. 팝업의 패널·스크롤·크기를 정하며, 비어 있는 채 배치한 드롭다운은 컴파일 경고입니다. |
| Dropdown Entry Widget Class | 선택. 각 옵션 엔트리 클래스의 재정의. `Reci Text List Item`을 구현해야 하고, 엔트리 자신이나 그 Desired Focus Widget이 `CommonButtonBase`여야 합니다. 비우면 팝업의 Options 리스트의 Entry Widget Class를 씁니다. |
| Selected Index | 읽기 전용. 선택된 옵션 인덱스, 옵션이 없으면 -1 |

<b>버튼 설정</b>

버튼은 팝업의 토글이라서 Click Method가 Mouse Down(Slate 콤보 버튼처럼, 열린 앵커를 누르면 다시 열지 않고 닫기 위해), Is Selectable, Is Toggleable, Interactable When Selected여야 하며 이것이 기본값입니다. 다르게 바꾸면 Blueprint 컴파일 경고가 나오고, 드롭다운이 구성될 때 한 번 보고하고 되돌립니다. 터치처럼 놓을 때 클릭되는 입력이 열린 앵커에서 시작하면 누름이 팝업을 닫고, 놓을 때 다시 열지 않습니다.

<b>함수와 이벤트</b>

| 함수·이벤트 | 설명 |
| --- | --- |
| `Set Dropdown Enum(Enum, CurrentEnumValue)` | 런타임 enum에서 옵션을 만듭니다. Hidden과 MAX 값은 제외되고, Current Enum Value가 초기 선택입니다. |
| `Set Dropdown Options(Options, SelectedIndex)` | 표시 텍스트에서 옵션을 만듭니다. Selected Index는 `On Selection Changed`를 발생시키지 않고 표시 옵션만 고르므로 데이터에서 언제든 옵션을 갱신할 수 있습니다. |
| `Set Selected Index(Index)` | 인덱스로 선택하고 `On Selection Changed`를 발생시킵니다. |
| `Get Selected Enum Value` | 선택한 enum 멤버 이름. 선택이 없으면 None |
| `Open Dropdown` / `Close Dropdown` / `Toggle Dropdown` / `Is Dropdown Open` | 열기·닫기·토글·열림 여부. 열면 포커스가 팝업의 리스트로 이동하고, 닫으면 열 때 포커스를 가졌던 위젯으로 돌아갑니다. |
| `On Selection Changed(SelectedEnum, SelectedValue, SelectedIndex)` | 선택이 바뀔 때. 텍스트로 만든 옵션은 enum 값이 None입니다. |
| `On Dropdown Open Changed(bIsOpen)` | 팝업이 열리거나 닫힐 때 |

- 포인터 클릭이나 Accept가 옵션을 고르고 팝업을 닫습니다. 커서 이동만으로는 고르지 않습니다.
- 열려 있는 동안 팝업은 입력 조정 레이어에 등록되어 Back이 팝업을 먼저 닫습니다.

### Reci Dropdown Popup

드롭다운이 여는 팝업입니다. 파생한 Widget Blueprint가 팝업의 표현(패널·스크롤·크기)을 정하고 옵션 리스트를 담습니다.

- `Options`라는 이름의 Reci List가 필요합니다(BindWidget).
- Options는 Reci Vertical Box, Reci Horizontal Box, Reci Tile Box 중 하나의 내용이어야 하며, 그렇지 않으면 컴파일 오류입니다. Selection Mode가 드롭다운이 설정하는 Single이 아니면 경고입니다.
- 열려 있는 동안 드롭다운이 Options의 항목과 Selection Mode(Single)를 정하고, 드롭다운에 Dropdown Entry Widget Class가 있으면 Entry Widget Class도 정합니다.

---

## Reci Text Block

줄 수를 제한하는 Common Text Block입니다.

| 속성 | 기본값 | 설명 |
| --- | --- | --- |
| Max Lines | 0 | 보여줄 최대 줄 수. 한 줄은 줄바꿈 없이 길면 말줄임표로 끝나고, 여러 줄은 줄바꿈하며 들어가는 마지막 줄이 말줄임표로 끝납니다. 높이 제한은 글꼴의 줄 높이 × 줄 수(Line Height Percentage와 Margin 포함)라서 텍스트 스타일을 따릅니다. 0이면 작성한 줄바꿈·넘침 처리를 그대로 둡니다. |

`Set Max Lines` / `Get Max Lines`로 런타임에 바꾸고 읽을 수 있습니다.

---

## 모션

### Reci Motion

위젯이 의미 상태와 표현을 소유하고, 모션 채널은 그 사이의 이동에 필요한 값·목표·시간만 소유합니다.

| 항목 | 설명 |
| --- | --- |
| Interpolation | Exponential(프레임 속도와 무관하고 움직이는 목표를 따라감) / Linear / Ease In / Ease Out / Ease In Out. 시간 기반 모드는 목표가 바뀌면 현재 샘플 값에서 다시 시작합니다. |
| Speed (기본 14) | 지수 응답 속도. 0이면 목표로 바로 이동합니다. |
| Duration (기본 0.2) | 지수가 아닌 모드의 재생 시간 |
| Ease Exponent (기본 2) | Ease In·Out·In Out의 곡선 지수 |
| Completion Tolerance (기본 0.01) | 남은 거리가 이 값 이하이면 목표에 정확히 정착합니다. |

- `FReciMotionSettings`는 `Reci Scroll Box`의 Scroll Motion과 `Reci Carousel Scroll Box`의 Center Motion이 쓰는 구조체이며, 모션 스케일 s 아래에서 Speed는 s로 나누고 Duration은 s를 곱합니다. s가 0이면 둘 다 0이 되어 목표로 바로 이동합니다.
- `FReciFloatMotion`은 값·목표·시간을 가진 float 모션 채널입니다. `FReciInertiaMotion`은 드래그가 남긴 속도와 놓은 뒤의 미끄러짐을 계산하며(내부용) 프레임 속도와 포인터 이벤트 속도에 의존하지 않습니다.

### Reci Motion Subsystem

로컬 플레이어마다 모션 스케일을 하나 갖는 서브시스템입니다.

| 함수 | 설명 |
| --- | --- |
| `Set Motion Scale(Scale)` | 0(꺼짐)~1(전체)로 설정합니다. 그 밖의 값이나 유한하지 않은 값은 거부되고 false를 반환하며 한 번 보고합니다. |
| `Get Motion Scale` | 플레이어의 모션 스케일. 지정하지 않았으면 프로젝트의 Default Motion Scale |
| `Get Motion Scale For Widget(Widget)` (정적) | 위젯의 소유 로컬 플레이어의 스케일. 소유 플레이어가 없으면(플레이어 없이 만들었거나 디자인 타임) 프로젝트의 Default Motion Scale |

- 모션 스케일 0이면 뷰포트와 캐러셀은 목표로 바로 이동하고, 놓은 드래그는 미끄러지지 않습니다. 0과 1 사이이면 시간·시상수·미끄러짐이 그 비율로 짧아집니다. 드래그는 항상 1:1입니다.
- 플러그인은 값을 저장하지 않습니다. 모션 설정 메뉴를 제공하는 게임이 값을 저장하고 매 세션 각 플레이어에 설정합니다.

---

## 프레젠테이션 위젯 (ReciCommonUIWidgets)

### Reci Carousel Scroll Box

Reci Scroll Box를 확장한, 선택 항목이 중앙에 오는 캐러셀 뷰포트입니다. 항목 데이터·선택·포커스·확정은 안에 담긴 Reci 리스트 소스가 맡습니다.

- 항목 강조(emphasis)를 구동하며, 중앙에 가까운 정도로 각 항목의 강조(0~1)를 정해 리스트에 전달합니다.
- 엔트리를 반복(루프)하는 뷰포트로서 `Looping Entries`가 켜진 Reci List의 사본을 옮깁니다.
- 강조를 구동하는 뷰포트이므로 중앙이 아닌 항목을 클릭하면 먼저 그 항목이 Driven Item(포커스 포함)이 되고, 중앙(Driven) 항목의 클릭만 확정합니다.

| 속성 | 기본값 | 설명 |
| --- | --- | --- |
| Snap To Closest Item | 켜짐 | 스크롤 뒤 가장 가까운 항목을 중앙에 정렬합니다. |
| Snap Delay | 0.12초 | 자동 정렬이 시작되기 전의 대기 시간 |
| Presentation Blend Distance | 0 | 표현 블렌드가 0이 되는 중앙으로부터의 거리. 0이면 뷰포트 크기의 절반 |
| Center Motion | Exponential, Speed 14 | 프로그램으로 항목을 중앙에 보낼 때의 모션. 모션 스케일 0이면 바로 중앙에 옵니다. |

| 함수·이벤트 | 설명 |
| --- | --- |
| `Set Centered Item Index(Index, bAnimate)` | 항목을 중앙으로 스크롤합니다. 모션 스케일 0이면 Animate는 효과가 없습니다. |
| `Get Centered Item Index` / `Get Centered Item` / `Get Centered Entry Widget` | 중앙에 가장 가까운 항목의 인덱스·원본 항목·실제 엔트리 위젯 |
| `Is Centering Programmatically` | 요청한 항목을 중앙으로 옮기는 중인지 |
| `Snap To Closest Item(bAnimate)` | 가장 가까운 항목을 중앙에 정렬합니다. |
| `Refresh Carousel` | 중앙 항목과 표현 블렌드를 다시 계산합니다. |
| `On Centered Item Changed(Item, ItemIndex)` | 다른 항목이 중앙에 가장 가까워질 때 |

- 휠은 이산적인 단계로 이동합니다.

### Reci Advanced List

`Reci List`를 확장해, 논리 항목마다 안정적인 두 표현(일반, 메인)을 유지합니다. 위젯 트리를 다시 만들지 않고 두 표현을 전환하거나 연속 블렌드로 섞습니다.

| 속성 | 기본값 | 설명 |
| --- | --- | --- |
| Entry Widget Class | 없음 | 일반 표현 |
| Main Entry Widget Class | 없음 | 강조된(메인) 표현. 각 일반 엔트리 옆에 만들어집니다. |
| Initial Main Item Index | 0 | 처음에 메인 표현으로 보이는 논리 항목 |
| Main Presentation Follows Focus | 켜짐 | 외부 표현 구동자가 없을 때, 메인 표현이 일반 포커스 변경을 따릅니다. |
| Confirm Main Item On Click | 켜짐 | Confirm On Item Click과 함께일 때 클릭이 메인으로 만든 항목을 확정합니다. 캐러셀에서는 중앙(메인) 항목의 클릭만 해당하고, 그 밖에서는 다른 항목을 클릭하면 같은 클릭으로 메인이 되고 확정됩니다. |

| 함수 | 설명 |
| --- | --- |
| `Set Main Entry Widget Class` | 메인 엔트리 클래스를 바꾸고 리스트 엔트리만 다시 만듭니다. |
| `Set Item Main Presentation Blend(ItemIndex, MainBlend)` | 한 항목의 일반 → 메인 표현 블렌드를 연속으로 정합니다. |
| `Refresh Advanced List Presentation Sizes` | 모든 일반·메인 표현의 크기를 다시 잽니다. |
| `Set Initial Main Item Index` | 초기 메인 인덱스를 바꾸고, 항목이 채워져 있으면 리스트에도 반영합니다. |

- Driven Item이 메인 표현을 가진 항목입니다.
- 강조를 구동하는 뷰포트(캐러셀)가 있으면 메인 표현은 메인 항목이 아니라 그 강조를 따르며, 강조 값으로 메인 표현을 섞습니다.

### Reci Two Level List Base

직교하는 두 축의 부모-자식 리스트를 다루는 동작 전용 위젯입니다. 배치·크기·여백·정렬·모션 기본값은 강제하지 않습니다. 부모 리스트는 이 위젯의 Widget Blueprint가, 자식 리스트는 각 행이 소유합니다.

<b>구성</b>

| 이름 | 소유 | 요구사항 |
| --- | --- | --- |
| `ParentList` | Two Level List Base의 Widget Blueprint | Reci Vertical Box 또는 Reci Horizontal Box 안에 바로 놓인 리스트 (BindWidget) |
| `ChildList` | 행 (Reci Two Level Item Base) | 부모 리스트 축과 교차하는 Reci Vertical 또는 Horizontal Box 안에 바로 놓인 리스트 (BindWidget) |

- 각 리스트의 호스트는 Reci Vertical·Horizontal Box와 그것을 유일한 자식으로 담은 Reci Scroll Box(있다면)입니다. 축은 그 박스에서 오며, 두 축이 같으면 구성 오류입니다.
- Widget Blueprint 컴파일러가 배치, 엔트리 클래스, 그리고 행 Blueprint를 통해 축을 검사하고, 바인딩이 덮어쓰거나 무시하는 속성을 작성자가 기본값에서 바꿨다면 경고합니다. 네이티브 트리나 런타임에 정한 클래스는 리스트를 만들 때 클래스당 한 번 검사합니다. 결과는 `Is Configuration Valid`로 읽습니다.
- 바인딩 중 Two Level List Base가 부모 리스트에 설정하는 값은 Selection Mode None, Clear Selection On Focus Return 끔, Allow Pointer Hover(이 위젯의 값), Advanced List일 때 Main Presentation Follows Focus와 Confirm Main Item On Click 끔입니다. 자식 리스트에는 Selection Mode Single이고 나머지는 같습니다. 바인딩이 풀리면 복원합니다. Confirm On Item Click, Selection Follows Navigation, Looping Entries는 무시합니다.
- 행은 `Reci Two Level Item Base`를 상속합니다. Reci Focus Style Button Base이면서 Reci List Item과 Reci Two Level Entry를 구현하며, `Parent Item`에 부모 데이터가 들어옵니다.

<b>속성</b>

| 속성 | 기본값 | 설명 |
| --- | --- | --- |
| Synchronize Child Selection | 꺼짐 | 모든 행에서 같은 자식 인덱스를 선택합니다. 짧은 행은 마지막 자식으로 맞춥니다. |
| Allow Pointer Hover | 꺼짐 | 호버 반응을 허용합니다. |
| Drag Trigger Distance | 10 (최소 1) | 누름이 드래그가 되기까지 필요한 이동 |

<b>함수</b>

| 함수 | 설명 |
| --- | --- |
| `Set Items(Items, ChildCountProvider)` | 부모 객체만 받습니다. 콜백이 각 부모의 자식 수를 돌려주며, 자식 객체는 필요하지 않습니다. |
| `Refresh Items` | 부모 데이터가 바뀐 뒤 자식 수를 다시 묻고 엔트리를 다시 만듭니다. |
| `Refresh Presentation` | 논리 선택은 바꾸지 않고 편집된 디자인 속성을 적용합니다. |
| `Set Focused Parent Index(ParentIndex, bGiveFocus)` | 포커스할 부모를 정합니다. |
| `Set Selected Child Index(ChildIndex)` | 자식 선택을 정합니다. |
| `Select Child(ParentIndex, ChildIndex, bGiveFocus)` | 부모와 자식을 한 번에 바꿉니다(자식 클릭). |
| `Navigate(Direction)` | 상하좌우 이동 |
| `Confirm Selection` | 확정합니다. |
| `Get Focused Parent`, `Get Focused Parent Index`, `Get Selected Child Index`, `Get Parent List`, `Get Child List(ParentIndex)` | 상태 읽기 |

<b>이벤트</b>

| 이벤트 | 설명 |
| --- | --- |
| On Focused Parent Changed (Parent, ParentIndex) | 포커스된 부모가 바뀔 때 |
| On Selection Changed (Parent, ParentIndex, ChildIndex) | 선택된 (부모, 자식) 쌍이 바뀔 때. 부모가 바뀔 때도 쌍이 바뀌므로 발생합니다. |
| On Confirmed (Parent, ParentIndex, ChildIndex) | 자식 클릭이나 드래그로는 발생하지 않으며, 명시적인 확정이 필요합니다. |

<b>Reci Two Level Entry (인터페이스)</b>

| 함수 | 설명 |
| --- | --- |
| `Set Child Item(Parent, ChildIndex)` | 자식은 부모에서 0부터 시작하는 인덱스로 데이터를 읽습니다. 자식 UObject는 만들지 않습니다. |
| `Update Two Level State(bParentFocused, bChildSelected, ParentIndex, ChildIndex)` | 일반·메인 두 디자인이 같은 상태를 받습니다. ChildIndex가 -1이면 부모 디자인입니다. |

Two Level List Base 자신이 `IReciInputFocusTarget`으로 입력 조정 레이어에 직접 등록해, 자기 안의 부모·자식 리스트 전체의 키·휠·드래그를 한 번에 라우팅합니다.

---

## 진단과 보고

- Reci는 지원할 수 없는 구성을 `LogReciCommonUI` 로그 카테고리로 보고합니다. 같은 구성을 입력마다 또는 재빌드마다 반복 보고하지 않도록, 같은 키는 프로세스당 한 번만 기록합니다(Warning과 Error). Error는 컨트롤을 비활성화하는 구성에 씁니다.
- 가능한 검사는 Widget Blueprint 컴파일 시점에도 합니다. 엔트리 클래스, 필수 이름의 위젯(BindWidget), 레이아웃 박스 배치, 드롭다운의 버튼 설정, 버튼의 `InputActionWidget` 종류 등이 대상입니다.
- 개발 빌드에서는 `IReciScreenInput`을 구현했지만 등록하지 않은 화면을 클래스당 한 번 보고합니다.
- 모듈에는 자동화 테스트 102개가 들어 있습니다.
