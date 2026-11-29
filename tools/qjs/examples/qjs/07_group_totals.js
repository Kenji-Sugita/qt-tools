// qjs 用サンプル
// 確認できること:
//   配列データの集計とカテゴリ別合算
// 読み込み方:
//   .load examples/qjs/07_group_totals.js
// 試し方:
//   groupSalesByCategory(sales)
//   sales

function groupSalesByCategory(rows) {
    const totals = {};

    for (const row of rows) {
        if (!totals[row.category]) {
            totals[row.category] = 0;
        }
        totals[row.category] += row.amount;
    }

    return totals;
}

const sales = [
    { category: "books", amount: 1200 },
    { category: "coffee", amount: 450 },
    { category: "books", amount: 800 }
];

JSON.stringify(groupSalesByCategory(sales));
