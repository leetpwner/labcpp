#!/usr/bin/env bash
set -euo pipefail

if [[ ! -f main.cpp ]]; then
  echo "FAIL: main.cpp отсутствует"
  exit 1
fi

c++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o /tmp/lab03-series-test

check_value() {
  local input="$1" expected="$2" tolerance="$3"
  local output series control
  output=$(printf '%s\n' "$input" | /tmp/lab03-series-test)
  series=$(printf '%s\n' "$output" | awk '/Сумма ряда +=/ { print $NF }')
  control=$(printf '%s\n' "$output" | awk '/Контрольная формула =/ { print $NF }')
  if [[ -z "$series" || -z "$control" ]]; then
    echo "FAIL: отсутствует результат для $input"
    exit 1
  fi
  awk -v got="$series" -v want="$expected" -v tol="$tolerance" \
    'BEGIN { if (got - want > tol || want - got > tol) exit 1 }' || {
    echo "FAIL: сумма ряда для $input равна $series, ожидалось $expected"
    exit 1
  }
  awk -v got="$control" -v want="$expected" -v tol="$tolerance" \
    'BEGIN { if (got - want > tol || want - got > tol) exit 1 }' || {
    echo "FAIL: контроль для $input равен $control, ожидалось $expected"
    exit 1
  }
}

check_value '1 0.000001' '0.158529015193' '0.000001'
check_value '-1 0.000001' '-0.158529015193' '0.000001'
check_value '2 0.000001' '0.272675643293' '0.000001'
check_value '0 0.000001' '0' '0.000001'

output=$(printf '1 0\n' | /tmp/lab03-series-test)
if [[ "$output" != *'Некорректные данные'* ]]; then
  echo 'FAIL: нулевая точность принята'
  exit 1
fi

echo 'Все проверки пройдены'
