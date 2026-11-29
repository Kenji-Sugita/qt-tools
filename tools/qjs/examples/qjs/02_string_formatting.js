// qjs 用サンプル
// 確認できること:
//   文字列連結と文字列整形
// 読み込み方:
//   .load examples/qjs/02_string_formatting.js
// 試し方:
//   fullName("Alan", "Turing")
//   initials("Alan", "Turing")

function fullName(firstName, lastName) {
    return (firstName + " " + lastName).trim();
}

function initials(firstName, lastName) {
    return firstName[0].toUpperCase() + lastName[0].toUpperCase();
}

console.log(fullName("Ada", "Lovelace"));
initials("Ada", "Lovelace");
