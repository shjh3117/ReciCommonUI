# Architecture

Reci Common UI는 게임 메뉴를 **Composer → Screen → 공용 위젯·데이터 → Reci Common UI** 4계층으로 나누는 단방향 아키텍처를 제시합니다.

---

## 4계층 구조

```mermaid
flowchart TB
  Level["Level Blueprint (BeginPlay: Composer 생성 및 Input Mode 설정)"] --> Composer["Composer (CommonActivatableWidget, Auto Activate ✓)"]
  Composer -->|"Push to Stack"| Screen["Screen (ReciActivatableWidget, Auto Activate ✗)"]
  Composer -->|"Push to ModalStack"| Modal["Modal Dialog (ReciActivatableWidget, Is Modal ✓)"]
  Screen -.->|"On... Dispatcher"| Composer
  Modal -.->|"On Closed Dispatcher"| Composer
  Screen --> Shared["공용 위젯 · 데이터 (ReciFocusStyleButtonBase / UserWidget / UObject)"]
  Shared --> Reci["ReciCommonUI / ReciCommonUIWidgets (C++)"]
```

**참조는 위에서 아래로만 향합니다.** 아래 계층은 상위 계층을 참조하지 않고 `On…` 이벤트 디스패처로 의도만 알립니다.

| Layer | 부모 클래스 | 소유하는 것 | 하지 않는 것 |
| --- | --- | --- | --- |
| **Composer** | `CommonActivatableWidget`<br>(Auto Activate ✓) | 맵당 1개. UI Input Mapping Context 추가, `Stack`·`ModalStack` 보유, 첫 Screen push, dispatcher 연결, modal push, 맵 전환 | Screen 내부 레이아웃·리스트 조작 |
| **Screen** | `ReciActivatableWidget`<br>(Auto Activate ✗) | 한 화면의 표시, 입력, 초기 포커스(`Desired Focus Widget`), Back 처리 | Composer·타 Screen 참조, 맵 전환, modal 직접 push |
| **공용 위젯·데이터** | `ReciFocusStyleButtonBase`<br>`UserWidget` · `UObject` | 리스트 엔트리, 버튼, 키 힌트, 아이템 데이터 | Screen 참조, **`CommonActivatableWidget` 상속 금지** |
| **Reci Common UI** | C++ | 입력 레이어, 리스트, 스크롤, 포커스, 키 힌트, 모션 | 게임 모듈 참조 |

---

## 시작 흐름

1. **Level Blueprint (`BeginPlay`)**: `Create Widget`(Composer, Owning Player = Player Controller 0) → `Add to Viewport` → `Set Input Mode UI Only` → `Set Show Mouse Cursor` ✓.
2. **Composer (`Construct`)**: `EnhancedInputLocalPlayerSubsystem`에 UI Input Mapping Context 추가 → `Stack`에 첫 Screen push.
3. **Screen 내부 하위 Page**: Page(`UserWidget`)도 dispatcher로 요청하고, Screen이 같은 이름의 자기 dispatcher로 Composer에 중계합니다. Composer는 결과를 Screen의 함수로 돌려줍니다.

::: danger 공용 위젯과 엔트리는 `CommonActivatableWidget`을 상속하지 마세요
Reci는 위젯이 속한 화면을 가장 가까운 `CommonActivatableWidget`으로 찾습니다. 엔트리가 이를 상속하면 activate된 적 없는 엔트리를 소속 Screen으로 인식해 입력과 힌트가 동작하지 않습니다.
:::

---

## 모듈 경계

- **`ReciCommonUI` (Core)**: 인터랙션 모델, 입력 레이어, 기본 위젯, 확장 포인트(Emphasis · Looping · Viewport hook). 엔진·CommonUI·Enhanced Input만 의존하며 `ReciCommonUIWidgets`를 참조하지 않습니다.
- **`ReciCommonUIWidgets` (선택)**: `ReciCarouselScrollBox`, `ReciAdvancedList`, `ReciTwoLevelListBase`. Core의 Public API만 사용하며, 화면에 배치하지 않으면 런타임 비용이 없습니다.

---

## Split-Screen 및 대규모 UI 확장

로컬 멀티플레이어나 모듈형 HUD가 필요한 프로젝트는 Composer를 Lyra Starter Game의 `PrimaryGameLayout`처럼 **플레이어별 루트 레이아웃 + 이름 붙은 레이어 스택**으로 확장할 수 있습니다. Reci의 입력 라우팅과 포커스 관리는 Local User별로 격리되어 동작합니다.
