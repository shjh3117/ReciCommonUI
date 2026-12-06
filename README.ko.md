# Reci Common UI

[English](README.md) · 한국어

![데모의 Lists page: −와 + button이 있는 entry, outline으로 표시된 focus된 entry, 키보드 key hint](Docs/Images/demo.png)

Reci Common UI는 CommonUI를 기반으로 입력을 통합하고 게임 메뉴 제작 구조를 제시하는 Unreal Engine 플러그인입니다.
그 중심은 화면 안의 입력을 받을 곳을 다시 정하는 입력 레이어입니다.

- **입력 레이어**: CommonUI에서 화면 안의 입력은 focus된 widget 하나로만 갑니다. Reci는 그 앞에 입력 레이어를 두어
  Screen이 입력을 받을 곳을 다시 정할 수 있게 합니다. focus가 다른 곳에 있어도 list를 움직이는 key, key를 누른
  순간에 처리해야 하는 입력, key 설정 화면의 key capture가 이 레이어로 동작합니다
  ([SPEC.ko.md](Docs/Reference/SPEC.ko.md#screen-key-stock-routing으로-안-될-때만)).
- **입력 통합**: 키보드, 게임패드, 마우스, 터치가 같은 hover, focus, selection, confirmation 규칙으로 동작합니다.
  navigation은 Enhanced Input mapping을 따르고, key hint는 지금 쓰는 장치의 key를 보여 줍니다.
- **Composer → Screen 구조**: map마다 Composer 하나가 Stack과 UI input mapping을 맡고, Screen은 자기 화면의 표시,
  입력, 초기 focus만 맡습니다. 참조는 아래로만 향하고, 위로는 dispatcher로 요청합니다. 데모가 이 구조로 만들어져
  있습니다([SPEC.ko.md](Docs/Reference/SPEC.ko.md#구조)).
- **focus를 받는 list entry**: CommonUI의 ListView 기반 list는 entry widget을 재활용하므로 entry 안의 버튼, slider,
  dropdown이 focus를 받지 못합니다. Reci list는 item마다 살아 있는 widget을 두어 entry 안의 control도 focus를 받게 하고, list를 다시 채워도
  focus를 잃지 않습니다.
- **데모 스타일**: text, border, button style과 widget이 데모에 들어 있어 시작점으로 쓸 수 있습니다. 테마(색, 간격
  등)는 Material 3을 따랐습니다.

```mermaid
flowchart LR
  Devices["키보드 · 게임패드<br/>마우스 · 터치"] --> EI["Enhanced Input"]
  EI -->|action| Reci
  CommonUI["CommonUI"] -->|기반| Reci
  subgraph Reci["Reci Common UI"]
    direction TB
    Hints["Key hint"]
    Lists["focus를 받는 list entry"]
    Input["입력 통합"]
    Layer["입력 레이어"]
  end
  Reci --> Menus["게임 메뉴"]
```

split-screen이나 modular UI가 필요하면 Composer를 Lyra Starter Game의 Primary Game Layout처럼 확장하면 됩니다.

이 저장소에는 플러그인(`Plugins/ReciCommonUI`)과 데모 프로젝트가 함께 들어 있습니다.

## 모듈

widget은 runtime module 두 개에 있습니다.

- **ReciCommonUI**(core): Reci Activatable Widget, Reci List와 layout host Reci Vertical Box, Reci Horizontal Box,
  Reci Tile Box, Reci Scroll Box, Reci Focus Style Button Base, Reci Mapped Key Text, Reci Text Block, Reci Dropdown
  Base와 Reci Dropdown Popup, 그리고 Reci UI Input Data class.
- **ReciCommonUIWidgets**(선택): Reci Carousel Scroll Box(looping carousel), Reci Advanced List, Reci Two Level
  List Base. 이 widget들은 core의 public API만 씁니다.

## 요구 사항

- Unreal Engine 5.8.
- C++ 프로젝트. 플러그인은 source로 배포되어 에디터가 compile하므로 Visual Studio 2022와 workload **Game
  development with C++**가 필요합니다.
- CommonUI 플러그인(CommonInput module 포함)과 Enhanced Input 플러그인. Reci Common UI가 둘 다 켭니다.

## 설치

`Plugins/ReciCommonUI`를 프로젝트의 `Plugins` 폴더에 복사한 뒤 `.uproject`를 열고 에디터가 module을 rebuild하게
합니다.

## 최소 프로젝트 설정

- Project Settings > Engine > General Settings > Default Classes > **Game Viewport Client Class** =
  `CommonGameViewportClient`(또는 그 subclass).
- Project Settings > Game > Common Input Settings > Input: **Input Data** = click, Back, navigation 네 방향 action을
  갖춘 **Reci UI Input Data**, **Enable Enhanced Input Support**를 켭니다.
- Project Settings > Engine > User Interface > Focus > **Render Focus Rule** = `Never`.
- `Config/DefaultEngine.ini`:

  ```ini
  [ConsoleVariables]
  CommonUI.ShouldVirtualAcceptSimulateMouseButton=0
  ```

- widget을 쓰는 C++ module은 `ReciCommonUIWidgets`에 의존해야 합니다. Blueprint는 아무것도 필요 없습니다.

Project Settings > Plugins > Reci Common UI에는 선택 설정 Navigation(Tab Navigation, Stick Dominant Axis)과 Motion이
있습니다. 각 설정은 참고 문서 [DESIGN.md](Docs/Architecture/DESIGN.md)에 설명되어 있습니다.

## 데모

`ReciCommonUIDemo.uproject`를 열고 module rebuild를 물으면 **Yes**를 누릅니다. 에디터와 게임은
`/ReciCommonUI/Demo/DemoMap`에서 시작합니다. Play를 누릅니다. 데모 자산은 `Plugins/ReciCommonUI/Content/Demo`에
있습니다(Content Browser > Settings > Show Plugin Content). level Blueprint가 `WBP_DemoComposer`를 띄우고, Composer가
`WBP_DemoScreen`을 push합니다. 화면에는 tab page 여섯 개가 있습니다.

- **Lists**: −/+ 버튼, Left와 Right, 옆 방향 drag로 value가 바뀌는 entry, 그리고 자기 key를 가진 버튼.
- **Choices**: text와 enum에서 만든 dropdown, 그리고 device마다 고정된 key-binding row.
- **Carousel**: selected card가 커지는 looping carousel.
- **Grid**: tile을 Accept나 click으로 toggle하는 Multi selection Tile Box.
- **Modal**: Composer에 요청해 `ModalStack`에 Is Modal dialog를 띄우는 버튼. dialog는 자기 Back handler입니다.
- **Two-Level**: child carousel을 가진 카테고리. On Confirmed가 그 쌍을 보여 줍니다.

## 문서

모든 문서는 [Docs/](Docs/README.md) 한 곳에 Diátaxis 4분면(튜토리얼 · 레퍼런스 · 설계 · 운영) 구조로 정리되어 있습니다.

- **[문서 허브](Docs/README.md)**: 전체 문서 지도와 상황별 읽기 순서.
- **[가이드](Docs/Guide.ko.md)** *(Tutorial)*: 빈 C++ 프로젝트에서 시작해 Unreal Editor에서 menu screen을 단계별로 만듭니다.
- **[SPEC.ko.md](Docs/Reference/SPEC.ko.md)** *(Reference)*: 플러그인이 제공하는 클래스·속성·이벤트와 UI 조립 레시피(사람·AI 에이전트 공용).
- **[DESIGN.md](Docs/Architecture/DESIGN.md)** *(Architecture)*: 설계 원칙·소유권·4계층 구조 허브 ([입력 라우팅](Docs/Architecture/InputRouting.md) · [컨트롤 동작](Docs/Architecture/Controls.md) · [확장·보고](Docs/Architecture/Extending.md)).
- **[테스트](Docs/Operations/Testing.md) · [트러블슈팅](Docs/Operations/Troubleshooting.md)** *(Operations)*: 빌드, 102개 자동화 테스트, 수동 QA 매트릭스, `LogReciCommonUI` 진단표.
- **[CHANGELOG.md](CHANGELOG.md)**: 버전별 변경 이력.

## License

MIT. [Plugins/ReciCommonUI/LICENSE](Plugins/ReciCommonUI/LICENSE)를 참고하세요.
