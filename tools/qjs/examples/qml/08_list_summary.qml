// qml 用サンプル
// 確認できること:
//   var 配列の参照と関数による件数取得
// 読み込み方:
//   .load examples/qml/08_list_summary.qml
// 試し方:
//   .qmlobjects
//   .qmlget summary text
//   .qmlcall root itemCount()
//   .qmlexpr root.items[0]

import QtQuick

Item {
    id: root
    objectName: "root"
    property var items: ["Ada", "Grace", "Linus"]

    Text {
        id: summary
        objectName: "summary"
        text: root.items.join(", ")
    }

    function itemCount() {
        return items.length;
    }
}
