#!/usr/bin/env bash
set -e

# 1. Получить актуальные ветки с сервера
git fetch origin

# 2. Переключиться на rooms-5
git switch rooms-5

# Обновить rooms-5
git pull --ff-only origin rooms-5

# Объединить main с rooms-5
git merge --no-ff --no-commit origin/main

# 3. Создать коммит
git commit -m "Merge main into rooms-5"

echo "Готово"
