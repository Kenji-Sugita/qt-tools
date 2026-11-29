// qml 用サンプル
// 確認できること:
//   property alias 経由で内部オブジェクトを操作する方法
// 読み込み方:
//   .load examples/qml/04_property_alias.qml
// 試し方:
//   .qmlobjects
//   .qmlget root titleText
//   .qmlset root titleText "Updated"
//   .qmlget titleLabel text

import QtQuick

Item {
    id: root
    objectName: "root"

    Text {
        id: titleLabel
        objectName: "titleLabel"
        text: "Hello"
    }

    property alias titleText: titleLabel.text
}
