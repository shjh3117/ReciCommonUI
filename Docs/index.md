---
layout: home

hero:
  name: Reci Common UI
  text: 입력을 통합하고 메뉴 구조를 제시하는 UE5 UI 플러그인
  tagline: CommonUI를 기반으로 키보드·게임패드·마우스·터치 입력을 통합하고, 화면 안의 입력 목적지를 다시 정하는 입력 레이어를 제공합니다.
  image:
    src: ./Images/demo.png
    alt: Reci Common UI 데모 Lists 페이지
  actions:
    - theme: brand
      text: Get Started
      link: /getting-started/overview
    - theme: alt
      text: Components Overview
      link: /components/overview
    - theme: alt
      text: GitHub
      link: https://github.com/shjh3117/ReciCommonUI

features:
  - title: 입력 레이어 (Input Layer)
    details: 포커스된 위젯 앞에서 팝업·스크린 단축키·키 캡처·포커스 컨트롤 순으로 입력 목적지를 결정합니다. 미사용 화면에서는 비용이 0입니다.
    link: /concepts/input-layer
  - title: 4종 디바이스 입력 통합
    details: 키보드, 게임패드, 마우스, 터치가 같은 hover·focus·selection·confirm 모델로 동작하고, 현재 장치의 실제 키 힌트만 표시합니다.
    link: /concepts/focus-and-modality
  - title: Composer → Screen 구조
    details: 맵마다 Composer 하나가 Stack·ModalStack·입력을 맡고, Screen은 자기 화면의 표시·입력·포커스만 소유하는 단방향 계층을 제시합니다.
    link: /concepts/architecture
  - title: Persistent 리스트 & 모션
    details: 엔트리를 재활용하지 않아 항목 안의 버튼·드롭다운에도 포커스가 닿으며, 프레임 독립 스크롤·캐러셀·2단계 리스트를 제공합니다.
    link: /components/overview
---
