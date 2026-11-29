// qml 用サンプル
// 確認できること:
//   parent を使った子オブジェクトのサイズ計算
// 読み込み方:
//   .load examples/qml/02_parent_child.qml
// 試し方:
//   .qmlobjects
//   .qmlget child width
//   .qmlset root width 300
//   .qmlget child width

import QtQuick

Rectangle {
    id: root
    objectName: "root"
    width: 240
    height: 120

    Rectangle {
        id: child
        objectName: "child"
        width: parent.width / 2
        height: parent.height / 2
    }
}
