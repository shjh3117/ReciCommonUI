# Motion

Slate의 기본 애니메이션 스크롤(`FInterpTo`)과 관성(`FInertialScrollManager`)은 프레임 레이트에 의존해 30fps와 144fps에서 감속 거리와 느낌이 달라집니다.  
Reci Common UI의 모든 뷰포트는 **`ReciMotion`** 을 통해서만 이동하며, 프레임 레이트와 무관하게 동일한 이동 거리와 감속 곡선을 보장합니다.

---

## 핵심 동작

- **1:1 드래그**: 포인터·터치 드래그는 콘텐츠를 손가락/커서와 1:1로 움직입니다.
- **프레임 독립 관성 (Glide)**: 드래그 종료 후 관성은 평활화된(smoothed) 속도로부터 계산되며, 어떤 프레임 레이트에서도 정확히 같은 거리를 이동합니다. 포인터가 멈춰 있는 동안에는 속도가 자연스럽게 감쇠합니다.
- **결정적 테스트 검증**: `FReciTestHarness::Advance()`로 다양한 델타 타임 간격에서도 동일한 최종 위치에 도달함을 자동화 테스트로 검증합니다.

---

## Motion Scale (접근성 모션 축소)

`UReciMotionSubsystem`을 통해 플레이어별로 모션 강도를 조절할 수 있습니다.

| `Motion Scale` 값 | 동작 |
| :---: | --- |
| **`1.0`** *(기본값)* | 풀 모션 (스크롤 보간 + 관성 glide) |
| **`0.0` ~ `1.0` 사이** | duration · time constant · glide 거리가 비율만큼 축소 (드래그는 항상 1:1 유지) |
| **`0.0`** | 뷰포트와 캐러셀이 glide 없이 즉시 목표 위치로 이동 |

- 플레이어별 설정이 없으면 **Project Settings > Plugins > Reci Common UI > Motion > Default Motion Scale** 값을 따릅니다.
- 플러그인은 모션 선호값을 디스크에 저장하지 않으며, 게임이 세이브 데이터에서 읽어 세션마다 `SetMotionScale`을 호출합니다.
- `UReciFocusStyleButtonBase::SetDisplayScale`은 애니메이션하지 않고 즉시 적용됩니다.

---

## 관련 코드
- [`ReciMotion.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Motion/ReciMotion.h) · [`.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Motion/ReciMotion.cpp)
- [`ReciMotionSubsystem.h`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Public/Motion/ReciMotionSubsystem.h) · [`.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Motion/ReciMotionSubsystem.cpp)
- 테스트: [`ReciMotionTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciMotionTest.cpp) · [`ReciMotionScaleSettingTest.cpp`](https://github.com/shjh3117/ReciCommonUI/blob/develop/Plugins/ReciCommonUI/Source/ReciCommonUI/Private/Tests/ReciMotionScaleSettingTest.cpp)
