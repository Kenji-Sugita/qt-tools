// qjs 用サンプル
// 確認できること:
//   filter と map を使った配列変換
// 読み込み方:
//   .load examples/qjs/03_array_filter_map.js
// 試し方:
//   numbers
//   evenSquares

const numbers = [1, 2, 3, 4, 5, 6];

const evenSquares = numbers
    .filter(function(number) {
        return number % 2 === 0;
    })
    .map(function(number) {
        return number * number;
    });

console.log(evenSquares.join(", "));
evenSquares.length;
