// qml 用サンプル
// 確認できること:
//   幾何情報から導かれる text バインディング
// 読み込み方:
//   .load examples/qml/09_geometry_summary.qml
// 試し方:
//   .qmlobjects
//   .qmlget areaLabel text
//   .qmlset root width 100
//   .qmlset root height 60

import QtQuick

Rectangle {
    id: root
    objectName: "root"
    width: 80
    height: 50

    Text {
        id: areaLabel
        objectName: "areaLabel"
        text: "area=" + (root.width * root.height)
    }
}
