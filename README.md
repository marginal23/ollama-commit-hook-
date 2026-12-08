# Лабораторная работа 01: сообщение коммита с локальной моделью

## Автор
Сатин

## Цель
Настроить Git-хук `prepare-commit-msg`, который по staged diff просит локальную модель в Ollama
написать английский заголовок коммита в формате [Conventional Commits](https://www.conventionalcommits.org/)
`type(scope): description`. Черновик появляется в Fork до нажатия Commit, человек проверяет и правит его сам.

## Как это работает
1. Git (или Fork) запускает хук и первым аргументом передаёт путь к файлу сообщения коммита.
2. Хук берёт `git diff --cached`, то есть только изменения из Stage, которые войдут в коммит.
3. Diff отправляется POST-запросом на `http://localhost:11434/api/generate` с полями `model`, `prompt`, `stream: false`.
4. Из поля `response` ответа берётся строка вида `fix(parser): handle empty input`, проверяется регулярным выражением
   и записывается в файл сообщения.

Когда хук ничего не генерирует:
- сообщение уже введено (например, `git commit -m "..."` или текст в поле Fork), оно сохраняется как есть;
- staged diff пуст;
- это merge, squash или `--amend`.

Если Ollama не запущена, не ответила за 45 секунд или ответ не похож на `type(scope): description`,
хук пишет причину в консоль и строками с `#` в поле сообщения, а коммит не блокирует: сообщение можно вписать вручную.

## Требования
- Ollama: https://ollama.com/download
- Модель: `ollama pull qwen2.5-coder:1.5b` (для сравнения можно `qwen2.5-coder:3b`)
- Git for Windows или Fork (у Fork есть встроенный Git с `sh` и `curl`)

## Установка
Папка `.git/hooks` не переносится при клонировании, поэтому хук хранится в `hooks/` и копируется вручную.

PowerShell, из корня репозитория:

```powershell
Copy-Item hooks\prepare-commit-msg .git\hooks\prepare-commit-msg
```

Git Bash:

```sh
cp hooks/prepare-commit-msg .git/hooks/prepare-commit-msg
chmod +x .git/hooks/prepare-commit-msg
```

У файла хука нет расширения. Проверка, что Git вообще запускает хуки: временно поставьте вместо него
`examples/prepare-commit-msg-minimal`, он просто дописывает строку `test: hook works`.

## Настройки
| Переменная окружения | По умолчанию | Что меняет |
|---|---|---|
| `OLLAMA_COMMIT_MODEL` | `qwen2.5-coder:1.5b` | модель |
| `OLLAMA_COMMIT_TIMEOUT` | `45` | тайм-аут запроса, секунды |
| `OLLAMA_COMMIT_URL` | `http://localhost:11434/api/generate` | адрес API |
| `OLLAMA_COMMIT_DISABLE` | не задана | `1` выключает хук |

## Использование в Fork
1. Откройте репозиторий в Fork, добавьте нужные изменения в Stage.
2. В поле сообщения коммита откройте меню и выберите **Run prepare-commit-msg hook**
   (название и место команды зависят от версии Fork).
3. Проверьте черновик, при необходимости исправьте и нажмите Commit.

## Структура проекта
- `hooks/prepare-commit-msg` -- сам хук
- `examples/prepare-commit-msg-minimal` -- минимальный хук для первой проверки
- `src/PriceCalculator.cpp` -- учебная программа, на изменениях которой показывается работа хука
- `README.md` -- описание и инструкция установки
- `LICENSE` -- лицензия MIT
- `.gitignore` -- исключения для Visual Studio
