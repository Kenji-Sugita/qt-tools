// qjs 用サンプル
// 確認できること:
//   オブジェクトを別の表示用データへ変換する処理
// 読み込み方:
//   .load examples/qjs/04_object_transform.js
// 試し方:
//   toDisplayUser({ id: 1, firstName: "Ada", lastName: "Lovelace", active: false })
//   user

function toDisplayUser(user) {
    return {
        id: user.id,
        name: (user.lastName + " " + user.firstName).trim(),
        activeLabel: user.active ? "Active" : "Inactive"
    };
}

const user = {
    id: 7,
    firstName: "Grace",
    lastName: "Hopper",
    active: true
};

JSON.stringify(toDisplayUser(user));
