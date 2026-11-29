// qml 用サンプル
// 確認できること:
//   関数呼び出しによる状態更新と text 反映
// 読み込み方:
//   .load examples/qml/10_counter_actions.qml
// 試し方:
//   .qmlobjects
//   .qmlcall root increment()
//   .qmlget counterLabel text
//   .qmlcall root reset()

import QtQuick

Item {
    id: root
    objectName: "root"
    property int count: 0

    Text {
        id: counterLabel
        objectName: "counterLabel"
        text: "count=" + root.count
    }

    function increment() {
        count += 1;
        return count;
    }

    function reset() {
        count = 0;
        return count;
    }
}
