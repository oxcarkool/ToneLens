#!/bin/bash
set -eu
cd "$(dirname "$0")"
out=local/ToneLens.vst3/Contents
rm -rf local/ToneLens.vst3
mkdir -p "$out/MacOS"
cp Info.plist "$out/"
files=()
for f in DPF-main/dgl/src/{Application,ApplicationPrivateData,Color,EventHandlers,Geometry,ImageBase,ImageBaseWidgets,Layout,Resources,SubWidget,SubWidgetPrivateData,TopLevelWidget,TopLevelWidgetPrivateData,Widget,WidgetPrivateData,Window,WindowPrivateData,OpenGL,OpenGL2,NanoVG}.cpp DPF-main/dgl/src/pugl.mm DPF-main/distrho/Distrho{Plugin,UI}Main.cpp DPF-main/distrho/DistrhoUI_macOS.mm ToneLens/{Plugin,View,CheckUI}.cpp; do files+=("$f"); done
xcrun clang++ -bundle -arch arm64 -arch x86_64 -mmacosx-version-min=11.0 -std=c++17 -O2 -fblocks -IDPF-main/dgl/src/pugl-upstream/include -IDPF-main/dgl/src/pugl-upstream/src -DDGL_OPENGL -DHAVE_DGL -DDISTRHO_PLUGIN_TARGET_VST3 -DDISTRHO_MACOS_NAMESPACE_TIME=448218 -IDPF-main/dgl -IDPF-main/distrho -IToneLens "${files[@]}" -framework Cocoa -framework CoreVideo -framework OpenGL -framework CoreFoundation -o "$out/MacOS/ToneLens"
codesign --force --sign - local/ToneLens.vst3
codesign --verify --strict local/ToneLens.vst3
