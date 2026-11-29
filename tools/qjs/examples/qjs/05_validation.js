// qjs 用サンプル
// 確認できること:
//   値の範囲制限と入力値の正規化
// 読み込み方:
//   .load examples/qjs/05_validation.js
// 試し方:
//   clamp(15, 0, 10)
//   normalizeScore(42)

function clamp(value, min, max) {
    return Math.max(min, Math.min(max, value));
}

function normalizeScore(rawScore) {
    return clamp(rawScore, 0, 100);
}

console.log(normalizeScore(-5));
console.log(normalizeScore(72));
normalizeScore(180);
