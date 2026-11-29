// qjs 用サンプル
// 確認できること:
//   QML へ持ち込みやすい純粋関数の書き方
// 読み込み方:
//   .load examples/qjs/09_qml_friendly_helpers.js
// 試し方:
//   statusLabel(8, false)
//   visibleItems([{ name: "A", hidden: false }, { name: "B", hidden: true }])

function statusLabel(count, isActive) {
    return (isActive ? "Active" : "Inactive") + " (" + count + ")";
}

function visibleItems(items) {
    return items.filter(function(item) {
        return !item.hidden;
    });
}

console.log(statusLabel(3, true));
visibleItems([
    { name: "A", hidden: false },
    { name: "B", hidden: true },
    { name: "C", hidden: false }
]).length;
