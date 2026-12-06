# Reci Common UI

## Introduction

**Reci Common UI**는 CommonUI를 기반으로 입력을 통합하고 게임 메뉴 제작 구조를 제시하는 Unreal Engine 플러그인입니다.  
그 중심은 화면 안의 입력을 받을 곳을 다시 정하는 **입력 레이어**입니다.

![Reci Common UI 데모 Lists 페이지](./Images/demo.png)

Unreal Engine의 기본 CommonUI와 Enhanced Input 위에 바로 얹어 쓸 수 있는 프로덕션 컴포넌트와 메뉴 설계 구조를 함께 제공하며, 게임 고유의 비주얼과 스타일은 Widget Blueprint에서 자유롭게 커스터마이징할 수 있습니다.

---

## Main Features

| Module / Folder | Description |
| --- | --- |
| **`ReciCommonUI / Interaction`** | 온디맨드 입력 전처리기(`FReciInputFocusCoordinator`)가 팝업 · 스크린 입력 · 포커스된 Reci 컨트롤 순으로 입력 목적지를 결정하고, 힌트용 선점 키를 계산합니다. |
| **`ReciCommonUI / Input`** | 포커스 위치와 무관한 스크린 액션, Raw 키 캡처, 도달 가능성 검사(`IReciScreenInput`)를 제공합니다. |
| **`ReciCommonUI / Navigation`** | 플레이어별 Enhanced Input 매핑을 Slate 내비게이션에 적용하고, `Stick Dominant Axis`와 `Tab Navigation`을 지원합니다. |
| **`ReciCommonUI / Focus`** | 현재 Slate 포커스를 `UWidget`으로 역탐색(`ReciFocusUtils`)해 장치 전환 시 포커스 유지를 지원합니다. |
| **`ReciCommonUI / Motion`** | 프레임 레이트 독립 스크롤·관성 보간(`ReciMotion`)과 플레이어별 `Motion Scale` 서브시스템을 제공합니다. |
| **`ReciCommonUI / Settings`** | 프로젝트 전역 설정(`UReciCommonUISettings`)과 내비게이션용 입력 데이터(`UReciUIInputData`)를 정의합니다. |
| **`ReciCommonUI / Widgets`** | `ReciActivatableWidget`, `ReciList` · 레이아웃 호스트 3종, `ReciScrollBox`, `ReciFocusStyleButtonBase`, `ReciMappedKeyText`, `ReciTextBlock`, `ReciDropdown`을 제공합니다. |
| **`ReciCommonUIWidgets`** | Core Public API만 사용해 구현된 `ReciCarouselScrollBox`, `ReciAdvancedList`, `ReciTwoLevelListBase`를 제공합니다. |

---

## How to Use These Docs

문서는 왼쪽 사이드바에서 네 가지 영역으로 탐색하거나 상단 `Ctrl+K`로 검색할 수 있습니다.

- **Getting Started**: 플러그인 설치, 필수 프로젝트 설정, 처음부터 메뉴 화면 하나를 완성하는 단계별 튜토리얼입니다.
- **Core Concepts**: 4계층 화면 구조, 입력 라우팅 레이어, 포커스·모달리티, 프레임 독립 모션의 동작 원리를 설명합니다.
- **Components**: 구현된 전체 컴포넌트 목록([Components Overview](./components/overview))과 각 위젯의 조립 방법·API를 다룹니다.
- **Reference**: 구현 스펙(`SPEC.ko`), 설계 원칙(`DESIGN`), 빌드·자동화 테스트·트러블슈팅(`Operations`) 레퍼런스입니다.

### Pre-requisite Knowledge

- Unreal Engine 5.8 (C++ 프로젝트, Visual Studio 2022)
- CommonUI 및 Enhanced Input 기본 개념

---

## Next Steps

- [Installation](./getting-started/installation) — 플러그인 복사 및 필수 프로젝트 설정 4가지
- [Components Overview](./components/overview) — 구현된 전체 컴포넌트 한눈에 보기
- [Quickstart (가이드)](./Guide.ko) — 빈 프로젝트에서 첫 메뉴 화면 만들기
