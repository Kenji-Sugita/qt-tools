#!/usr/bin/env bash
set -euo pipefail

binary_path="$1"
source_dir="$2"

cd "$source_dir"

run_qjs() {
    local input="$1"
    printf "%s" "$input" | "$binary_path"
}

run_qml() {
    local input="$1"
    QT_QPA_PLATFORM=offscreen printf "%s" "$input" | QT_QPA_PLATFORM=offscreen "$binary_path" --engine qml
}

assert_contains() {
    local haystack="$1"
    local needle="$2"
    if [[ "$haystack" != *"$needle"* ]]; then
        echo "Expected output to contain: $needle" >&2
        echo "--- output ---" >&2
        echo "$haystack" >&2
        echo "--------------" >&2
        exit 1
    fi
}

qjs_output="$(run_qjs $'.examples qjs\n.load examples/qjs/01_basic_math.js\n.reset\n1 + 1\n\n.q\n')"
assert_contains "$qjs_output" "[qjs]"
assert_contains "$qjs_output" "examples/qjs/01_basic_math.js"
assert_contains "$qjs_output" "Session reset."
assert_contains "$qjs_output" $'\n2\n'

context_json="$(mktemp "${TMPDIR:-/tmp}/qjs_context_XXXXXX.json")"
cat > "$context_json" <<'JSON'
{
  "userName": "Ada"
}
JSON

qml_input="$(printf '.qmlcontextload %s\n.load examples/qml/06_nested_object_lookup.qml\n.qmlget message text\n.qmlobjects\n.qmlexpr message.text\n.reset\n.qmlcontexts\n.q\n' "$context_json")"
qml_output="$(run_qml "$qml_input")"
assert_contains "$qml_output" "Loaded 1 context property"
assert_contains "$qml_output" "Hello, Ada"
assert_contains "$qml_output" "message (QQuickText"
assert_contains "$qml_output" "Session reset."
assert_contains "$qml_output" "No context properties configured."

rm -f "$context_json"

invalid_qml="$(mktemp "${TMPDIR:-/tmp}/qjs_invalid_XXXXXX.qml")"
cat > "$invalid_qml" <<'QML'
import QtQuick

Item {
    width:
}
QML

error_input="$(printf '.load %s\n.q\n' "$invalid_qml")"
error_output="$(run_qml "$error_input" 2>&1 || true)"
assert_contains "$error_output" "$(basename "$invalid_qml")"
assert_contains "$error_output" "Expected token"

rm -f "$invalid_qml"
