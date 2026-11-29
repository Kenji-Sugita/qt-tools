// qml 用サンプル
// 確認できること:
//   bool プロパティで visible と text を切り替えるバインディング
// 読み込み方:
//   .load examples/qml/05_visibility_toggle.qml
// 試し方:
//   .qmlobjects
//   .qmlget details visible
//   .qmlset root detailsVisible true
//   .qmlget details text

import QtQuick

Item {
    id: root
    objectName: "root"
    property bool detailsVisible: false

    Text {
        id: details
        objectName: "details"
        visible: root.detailsVisible
        text: visible ? "details shown" : "details hidden"
    }
}
