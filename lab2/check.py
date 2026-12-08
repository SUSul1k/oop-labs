from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parent


def run(data):
    return subprocess.run(
        [str(ROOT / 'lab2.exe')], input=data, capture_output=True,
        encoding='utf-8', timeout=10,
    )


data = (ROOT / 'input.txt').read_text(encoding='utf-8')
result = run(data)
assert result.returncode == 0, result.stderr
output = result.stdout.split('\nДанные книги\n', 1)[1]
expected = '''Название: Капитанская дочка
Цена: 450.5 руб.
Количество страниц: 320
Продажи за месяц 1: 12000 руб.
Продажи за месяц 2: 15000 руб.
Продажи за месяц 3: 18000 руб.

Данные аудиокниги
Название: Капитанская дочка Аудиокнига
Цена: 299.9 руб.
Время записи: 185.5 мин.
Продажи за месяц 1: 5000 руб.
Продажи за месяц 2: 6500 руб.
Продажи за месяц 3: 7000 руб.
'''
assert output == expected, output
assert result.stderr == ''
(ROOT / 'result.txt').write_text(result.stdout, encoding='utf-8')
(ROOT / 'result_excerpt.txt').write_text('Данные книги\n' + output, encoding='utf-8')

lines = data.splitlines()
checks = 1
for index in [1, 3, 4, 5, 7, 9, 10, 11]:
    changed = lines.copy()
    changed[index] = '-1'
    invalid = run('\n'.join(changed) + '\n')
    assert invalid.returncode == 1 and 'Ошибка:' in invalid.stderr
    checks += 1
for index in [2, 8]:
    for value in ['0', '-1']:
        changed = lines.copy()
        changed[index] = value
        invalid = run('\n'.join(changed) + '\n')
        assert invalid.returncode == 1 and 'Ошибка:' in invalid.stderr
        checks += 1
for index in range(1, 12):
    if index == 6:
        continue
    changed = lines.copy()
    changed[index] = 'abc'
    invalid = run('\n'.join(changed) + '\n')
    assert invalid.returncode == 1 and 'Ошибка:' in invalid.stderr
    checks += 1
for size in range(len(lines)):
    invalid = run('\n'.join(lines[:size]))
    assert invalid.returncode == 1 and 'Ошибка:' in invalid.stderr
    checks += 1
zero_sales = lines.copy()
for index in [1, 3, 4, 5, 7, 9, 10, 11]:
    zero_sales[index] = '0'
assert run('\n'.join(zero_sales)).returncode == 0
checks += 1
print(f'Проверок пройдено: {checks}')
