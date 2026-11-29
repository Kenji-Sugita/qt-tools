// qjs 用サンプル
// 確認できること:
//   表示用データの組み立て
// 読み込み方:
//   .load examples/qjs/10_table_builder.js
// 試し方:
//   summary
//   buildSummaryRows({ count: 2, min: 1, max: 9 })

function makeRow(label, value) {
    return { label: label, value: value };
}

function buildSummaryRows(stats) {
    return [
        makeRow("Count", stats.count),
        makeRow("Min", stats.min),
        makeRow("Max", stats.max)
    ];
}

const summary = buildSummaryRows({
    count: 12,
    min: 3,
    max: 98
});

summary.map(function(row) {
    return row.label + ": " + row.value;
}).join(" | ");
