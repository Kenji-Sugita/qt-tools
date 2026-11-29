// qjs 用サンプル
// 確認できること:
//   基本的な関数定義と数値計算
// 読み込み方:
//   .load examples/qjs/01_basic_math.js
// 試し方:
//   add(10, 5)
//   average([1, 2, 3, 4, 5])

function add(a, b) {
    return a + b;
}

function average(values) {
    let sum = 0;
    for (const value of values) {
        sum += value;
    }
    return sum / values.length;
}

console.log("add(3, 4) =", add(3, 4));
average([10, 20, 30, 40]);
