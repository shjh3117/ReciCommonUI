# Reci Common UI

## Introduction

**Reci Common UI**는 CommonUI를 기반으로 입력을 통합하고 게임 메뉴 제작 구조를 제시하는 Unreal Engine 플러그인입니다.  
그 중심은 화면 안의 입력을 받을 곳을 다시 정하는 **입력 레이어**입니다.

![Reci Common UI 데모 Lists 페이지](./Images/demo.png)

Unreal Engine의 기본 CommonUI와 Enhanced Input 위에 바로 얹어 쓸 수 있는 프로덕션 컴포넌트와 메뉴 설계 구조를 함께 제공하며, 게임 고유의 비주얼과 스타일은 Widget Blueprint에서 자유롭게 커스터마이징할 수 있습니다.

---

## Advantages of Reci Common UI

- **입력을 한 번에 통합**: 키보드, 게임패드, 마우스, 터치가 같은 hover · focus · selection · confirmation 규칙으로 동작합니다. 디바이스마다 예외 처리를 따로 짤 필요가 없습니다.
- **엔트리 안쪽까지 자유로운 UI**: 리스트 엔트리를 재활용하지 않으므로 항목 안의 버튼, 드롭다운, 수치 조절 컨트롤까지 그대로 포커스와 조작이 닿습니다.
- **검증된 메뉴 제작 구조**: `Composer → Screen → 공용 위젯` 단방향 계층으로 화면·모달·입력 매핑을 깔끔하게 분리할 수 있습니다.
- **원하는 만큼만 가볍게 도입**: 코어 모듈과 선택 위젯 모듈이 분리되어 있고, 사용하지 않는 화면에서는 입력 레이어 비용이 발생하지 않습니다.
- **데모 스타일로 바로 시작**: Material 3 기반 데모 스타일과 6개 탭 예제 화면이 포함되어 있어 곧바로 참고·복사해 시작할 수 있습니다.

---

## Main Features

| Feature | Description |
| --- | --- |
| **Input Layer** | 포커스된 위젯 앞에서 팝업·스크린 단축키·키 캡처·포커스 컨트롤 순으로 입력 목적지를 결정합니다. |
| **Unified Navigation** | 플레이어별 Enhanced Input 매핑이 방향 이동·Accept·Back에 적용되며, 아날로그 스틱 주축 제한을 지원합니다. |
| **Focus Preservation** | 입력 장치가 바뀌어도 현재 화면 안의 유효한 포커스를 별도 오버라이드 없이 유지합니다. |
| **Dynamic Key Hints** | 현재 장치에 맞는 키·글리프만 표시하고, 앞선 핸들러가 선점한 키와 터치 환경의 힌트를 자동 처리합니다. |
| **Persistent Lists & Motion** | 엔트리가 유지되는 리스트와 프레임 레이트 독립 스크롤·모션 스케일을 제공합니다. |
| **Optional Presentation Widgets** | 루핑 캐러셀, 이중 프레젠테이션 리스트, 직교 2단계 리스트를 선택 모듈로 제공합니다. |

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
