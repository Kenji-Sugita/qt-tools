// qml 用サンプル
// 確認できること:
//   QML オブジェクト上の関数呼び出しとプロパティ更新
// 読み込み方:
//   .load examples/qml/07_function_calls.qml
// 試し方:
//   .qmlobjects
//   .qmlcall root add(5)
//   .qmlcall root setBase(20)
//   .qmlexpr root.base

import QtQuick

Item {
    id: root
    objectName: "root"
    property int base: 10

    function add(value) {
        return base + value;
    }

    function setBase(value) {
        base = value;
        return base;
    }
}
