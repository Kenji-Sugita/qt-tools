// qml 用サンプル
// 確認できること:
//   context property とネストした QML オブジェクト参照
// 読み込み方:
//   .qmlcontext userName "Ada"
//   .load examples/qml/06_nested_object_lookup.qml
// 試し方:
//   .qmlget message text
//   .qmlobjects
//   .qmlcontext userName "Grace"
//   .qmlreload
//   .qmlget panel objectName

import QtQuick

Item {
    id: root
    objectName: "root"
    property string greeting: "Hello"

    Item {
        id: panel
        objectName: "panel"

        Text {
            id: message
            objectName: "message"
            text: root.greeting + ", " + userName
        }
    }
}
