# Input Layer

CommonUI에서 화면 안의 입력은 포커스된 위젯 하나로만 전달됩니다. Reci Common UI는 그 앞에 선택적 입력 레이어(`FReciInputFocusCoordinator`)를 두어 **선언된 우선순위에 따라 입력마다 정확히 하나의 목적지**를 고릅니다.

---

## 입력 라우팅 우선순위

```mermaid
flowchart TD
  In["입력 도착 (Local User / Active Layer)"] --> Mode{"Input Mode = Menu 또는 All?"}
  Mode -->|No: Game| Stock["Stock Path (CommonUI / Slate / Enhanced Input)"]
  Mode -->|Yes| Raw{"Text Field 또는 선택 중인 Key Selector Focus?"}
  Raw -->|Yes| Stock
  Raw -->|No| Guard{"장치 변경으로 Focus 이동한 첫 키\n또는 Non-dominant stick key?"}
  Guard -->|Yes| Consume["Consume (repeat·release까지 차단)"]
  Guard -->|No| Popup{"열린 Popup 있음?"}
  Popup -->|Yes| PopupPath["Popup Back 닫기 → Popup 안 Reci List"]
  PopupPath -->|미처리| Stock
  Popup -->|No| Screen["가장 안쪽 등록 Screen부터:\n1. Raw Key Capture → 2. Screen Action (Is Modal에서 체인 종료)"]
  Screen -->|미처리| Ctrl["포커스된 Reci Control"]
  Ctrl -->|미처리| Stock
```

### 핵심 보장
- **단일 목적지 · 무-버블링**: 한 번의 press는 최대 한 번만 confirm하며, repeat와 release는 화면이 바뀌더라도 press가 간 목적지로만 전달됩니다.
- **온디맨드 설치**: Reci 컨트롤·스크린·팝업이 등록되어 있거나 입력이 유지되는 동안만 전처리기를 설치하며, 마지막 것이 사라진 다음 프레임에 제거됩니다.
- **Raw Input 보호**: 텍스트 입력 필드나 키 선택 중인 Key Selector에 포커스가 있으면 팝업 Back을 포함한 모든 입력에서 비켜섭니다.

---

## Enhanced Input 내비게이션 & 아날로그 스틱

### `ReciUIInputData`
Common Input Settings에 `ReciUIInputData`를 지정하면 각 플레이어의 Enhanced Input 매핑이 Slate의 상하좌우·Accept·Back에 자동 반영됩니다.
- `Mapped Keys Replace Default Keys`가 켜져 있으면 매핑한 키가 해당 장치의 Slate 기본 키를 대체하고, 꺼져 있으면 추가됩니다.
- 마우스 버튼과 터치는 절대 내비게이션 키로 취급되지 않습니다.

### `Stick Dominant Axis`
Unity uGUI의 `StandaloneInputModule` 규칙을 Slate threshold·repeat timing 위에 적용합니다.
- 스틱을 대각선으로 밀어도 더 많이 민 **1개 축**으로만 이동합니다.
- 직전 이동과 90도 이내이면 `RepeatDelay` 후 반복, 90도 이상 틀면 즉시 `RepeatRate`로 반응하고, 중립 복귀 시 리셋됩니다.
- Deflection당 단일 owner를 가지며, 거절된 deflection은 통째로 Slate로 넘어가 리스트 끝에서 바깥 컨트롤로 자연스럽게 빠져나올 수 있습니다.

---

## Screen Input & Raw Key Capture

stock 라우팅으로 처리할 수 없는 스크린 입력(포커스가 다른 곳에 있는 동안 리스트를 drive하는 키, key-down 시점을 정밀하게 재는 입력, 키바인딩 캡처)은 `IReciScreenInput`으로 처리합니다.

1. Screen에 **`Reci Screen Input`** 인터페이스를 구현합니다.
2. 활성화 시 `RegisterScreenInput(self)`, 비활성화 시 `UnregisterScreenInput(self)`를 호출합니다.
3. Screen의 Input Mapping 액션이 `HandleReciScreenAction`으로 도착하며, 처리한 액션마다 `true`를 반환합니다(일시 비활성화는 `IsReciScreenActionSuspended`).
4. 키바인딩 편집 화면에서는 `IsCapturingReciScreenKeys`가 `true`인 동안 `HandleReciScreenKey`로 모든 키를 먼저 받습니다.
5. 외부 타이밍 플러그인이 있다면 `FReciInputFocusCoordinator::SetEventTimeResolver` seam을 연결해 key-down 시각을 공급할 수 있습니다.

::: tip 도달 가능성 자동 검사
방향키를 Screen Action으로 직접 받는 화면은 등록 시 `RegisterScreenInput`이 모든 컨트롤과 액션에 대체 키·힌트가 있는지 자동 검사해 경고합니다. 개발 중 언제든 `CheckScreenReachability`로 조회할 수 있습니다.
:::

---

## 관련 코드
- [`ReciInputFocusCoordinator.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Interaction/ReciInputFocusCoordinator.h) · [`.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Interaction/ReciInputFocusCoordinator.cpp)
- [`ReciKeyRouting.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Interaction/ReciKeyRouting.cpp) · [`ReciEnhancedInputNavigationConfig.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Navigation/ReciEnhancedInputNavigationConfig.cpp)
- [`ReciScreenInput.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Input/ReciScreenInput.h)
