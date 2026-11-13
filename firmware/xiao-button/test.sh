#!/usr/bin/env bash
# SPDX-License-Identifier: MIT
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
mkdir -p "$root/local/xiao-button"
${CXX:-c++} -std=c++11 -Wall -Wextra -Werror -pedantic \
  -fsanitize=address,undefined -fno-omit-frame-pointer \
  "$here/tests/logic.cpp" -o "$root/local/xiao-button/logic-test"
"$root/local/xiao-button/logic-test"
PYTHONPATH="$here" python3 -m unittest discover -s "$here/tests" -p 'test_*.py' -v
