import numpy as np
import matplotlib
# Включаем фоновый режим, чтобы график строился без окна (для WSL)
matplotlib.use('Agg') 
import matplotlib.pyplot as plt

# --- Данные для задачи 12 ---
# Возьмем емкость одного конденсатора за 1 условную единицу
C = 1.0

# Считаем эквивалентные емкости для разных вариантов соединения 5 конденсаторов:
C_1 = C
C_par = 5 * C
C_ser = C / 5
C_mixed = 2 * C

# Названия для графика
labels = ['1 конденсатор', '5 параллельно', '5 последовательно', 'Наша схема\n(2+2 послед. || 1)']
capacitances = [C_1, C_par, C_ser, C_mixed]

# Считаем отношение периодов T / T_1 (где T ~ sqrt(C))
period_ratios = [np.sqrt(c) for c in capacitances]

# --- Построение графика ---
fig, ax = plt.subplots(figsize=(10, 6))

# Цвета: серый для неправильных, зеленый для правильного
colors = ['lightgray', 'lightgray', 'lightgray', 'mediumseagreen']

# Рисуем столбцы
bars = ax.bar(labels, period_ratios, color=colors, edgecolor='black')

# Красная линия - наша цель (sqrt(2))
ax.axhline(y=np.sqrt(2), color='red', linestyle='--', linewidth=2, label='Цель по условию: \( \\sqrt{2} \\approx 1.414 \)')

# Подписываем значения над столбцами
for bar in bars:
    yval = bar.get_height()
    ax.text(bar.get_x() + bar.get_width()/2, yval + 0.05, f'{yval:.3f}', ha='center', va='bottom', fontsize=12, fontweight='bold')

# Настройки графика
ax.set_title('Задача 12: Отношение периода к периоду с одним конденсатором (T / T_1)', fontsize=14)
ax.set_ylabel('Отношение периодов (T / T_1)', fontsize=12)
ax.set_ylim(0, 2.5)
ax.legend(fontsize=12)
ax.grid(axis='y', linestyle='--', alpha=0.7)

plt.tight_layout()

# --- СОХРАНЕНИЕ ГРАФИКА В ФАЙЛ ---
plt.savefig('graph12.png', dpi=300)
print("График успешно сохранен в файл graph12.png!")

# --- Вывод текстового пояснения в консоль ---
print("\n--- РЕШЕНИЕ ЗАДАЧИ 12 ---")
print("Чтобы период увеличился в sqrt(2) раз, емкость должна увеличиться в 2 раза.")
print("Емкость нашей схемы: 2 * C. Это то, что нужно!\n")
print("Схема соединения (5 конденсаторов):")
print("  [Ветвь 1: C --- C]  (последовательно)")
print("          |")
print("  [Ветвь 2: C --- C]  (последовательно)")
print("          |")
print("  [Ветвь 3:    C   ]  (пятый конденсатор)")
print("\nЭти три ветви соединяются ПАРАЛЛЕЛЬНО между собой.")
print("Итоговая емкость: C/2 + C/2 + C = 2C.")