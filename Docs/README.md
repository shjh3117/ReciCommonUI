# Reci Common UI 문서 허브

Reci Common UI 문서는 글로벌 표준인 **Diátaxis 4분면** 구조로 `Docs/` 한 곳에 정리되어 있으며, **사람과 AI 에이전트 모두가 중복 없이(SSOT)** 참고할 수 있도록 도메인별로 분리되어 있습니다.

## 한눈에 보는 문서 지도

| 구분 (Diátaxis) | 문서 | 용도 |
| --- | --- | --- |
| **1. Tutorial** *(따라 만들기)* | [Guide.ko.md](Guide.ko.md) · [Guide.md](Guide.md) | 빈 C++ 프로젝트에서 첫 메뉴 화면을 단계별로 완성 |
| **2. Reference** *(사전 · 조립 레시피)* | [Reference/SPEC.ko.md](Reference/SPEC.ko.md) · [SPEC.md](Reference/SPEC.md) | 클래스·속성·함수·이벤트 목록, 위젯 계층 트리, 조립 레시피 |
| **3. Architecture** *(설계 · 원리)* | [Architecture/DESIGN.md](Architecture/DESIGN.md) | 설계 허브: 목적, 15개 원칙, 소유권, 4계층 구조, 설정, 비목표, Known deviations |
| | [Architecture/InputRouting.md](Architecture/InputRouting.md) | 입력 우선순위, Sticks, 포인터/터치, Screen Input, Raw Capture, Focus 배치 |
| | [Architecture/Controls.md](Architecture/Controls.md) | 상태 모델, Lists, 팝업/드롭다운, Key Hints, Two-Level List, Motion |
| | [Architecture/Extending.md](Architecture/Extending.md) | 새 위젯·입력 배치 결정 트리, Extension Point, 보고 규칙, UE 업그레이드 접점 |
| **4. Operations** *(테스트 · 트러블슈팅)* | [Operations/Testing.md](Operations/Testing.md) | 빌드, 102개 자동화 테스트 실행·카탈로그, 수동 QA 매트릭스 |
| | [Operations/Troubleshooting.md](Operations/Troubleshooting.md) | `LogReciCommonUI` 진단표, 증상별 해결 런북, 마이그레이션 가이드 |

---

## 상황별 추천 읽기 순서

- **처음 도입하는 개발자**: [README.ko.md](../README.ko.md) → [Guide.ko.md](Guide.ko.md) → [Reference/SPEC.ko.md](Reference/SPEC.ko.md)
- **새 화면 / 위젯을 빠르게 조립할 때**: [Reference/SPEC.ko.md](Reference/SPEC.ko.md) → 필요 시 [Operations/Troubleshooting.md](Operations/Troubleshooting.md)
- **플러그인 C++ 코드를 수정·확장할 때 (사람 & AI 에이전트)**:
  1. [Architecture/DESIGN.md](Architecture/DESIGN.md)로 원칙·소유권 확인
  2. 작업 영역에 따라 [InputRouting.md](Architecture/InputRouting.md), [Controls.md](Architecture/Controls.md), [Extending.md](Architecture/Extending.md) 중 해당 문서만 정독
  3. 수정 후 [Operations/Testing.md](Operations/Testing.md) 커맨드로 자동화 테스트 102건 검증
- **버전 변경 이력**: [CHANGELOG.md](../CHANGELOG.md)
