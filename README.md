# my-effect-plugin

멀티이펙터 1탄

JUCE 기반 기타 이펙터 프로젝트입니다. 독립 실행 앱(Standalone), VST3, AU 플러그인으로 빌드됩니다.

## 현재 상태 (뼈대)
- 입력 게인(dB) 하나가 들어 있는 최소 구성입니다.
- 이후 단계: 노이즈게이트 → 앰프 모델(.nam / .json) → 캐비닛 IR(.wav) → 딜레이·리버브 등

## 빌드 방법

### macOS (Logic Pro / Ableton Live용)
```bash
cmake -S . -B build -G Xcode
cmake --build build --config Release
```
결과물은 `build/MyEffectPlugin_artefacts/Release/` 아래에 생깁니다.
- `Standalone/My Effect Plugin.app`
- `VST3/My Effect Plugin.vst3`
- `AU/My Effect Plugin.component`

### Linux (빌드 확인용)
```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

JUCE 9.0.6은 CMake가 자동으로 내려받습니다(`FetchContent`).
