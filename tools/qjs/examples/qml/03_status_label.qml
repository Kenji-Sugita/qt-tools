// qml 用サンプル
// 確認できること:
//   複数プロパティに依存する text バインディング
// 読み込み方:
//   .load examples/qml/03_status_label.qml
// 試し方:
//   .qmlobjects
//   .qmlget label text
//   .qmlset root count 10
//   .qmlset root active false

import QtQuick

Item {
    id: root
    objectName: "root"
    property int count: 3
    property bool active: true

    Text {
        id: label
        objectName: "label"
        text: (root.active ? "Active" : "Inactive") + " (" + root.count + ")"
    }
}
