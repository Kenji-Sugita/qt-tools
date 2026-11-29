// qml 用サンプル
// 確認できること:
//   width に応じて text が変わるバインディング
// 読み込み方:
//   .load examples/qml/01_width_binding.qml
// 試し方:
//   .qmlobjects
//   .qmlget label text
//   .qmlset root width 100
//   .qmlcall root doubledWidth()

import QtQuick

Item {
    id: root
    objectName: "root"
    width: 320

    Text {
        id: label
        objectName: "label"
        text: root.width > 200 ? "wide" : "narrow"
    }

    function doubledWidth() {
        return width * 2;
    }
}
