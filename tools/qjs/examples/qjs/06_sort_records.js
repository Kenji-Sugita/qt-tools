// qjs 用サンプル
// 確認できること:
//   オブジェクト配列のソート
// 読み込み方:
//   .load examples/qjs/06_sort_records.js
// 試し方:
//   tasks
//   tasks.map(function(task) { return task.priority; })

const tasks = [
    { title: "write tests", priority: 2 },
    { title: "fix bug", priority: 0 },
    { title: "update docs", priority: 1 }
];

tasks.sort(function(left, right) {
    return left.priority - right.priority;
});

tasks.map(function(task) {
    return task.title;
}).join(" -> ");
