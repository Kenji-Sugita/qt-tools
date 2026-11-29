// qjs 用サンプル
// 確認できること:
//   switch を使った状態遷移
// 読み込み方:
//   .load examples/qjs/08_state_machine.js
// 試し方:
//   nextTrafficLight("yellow")
//   nextTrafficLight("blue")

function nextTrafficLight(current) {
    switch (current) {
    case "red":
        return "green";
    case "green":
        return "yellow";
    case "yellow":
        return "red";
    default:
        return "unknown";
    }
}

console.log(nextTrafficLight("red"));
nextTrafficLight("green");
