import tkinter as tk
from tkinter import messagebox
import random


class MemoryGame:
    """Игра 'Найди пару' (Memory)."""

    def __init__(self, root):
        self.root = root
        self.root.title("Найди пару")
        self.root.geometry("400x500")
        self.root.resizable(False, False)
        self.root.configure(bg="#F8F9FA")

        # Игровые переменные
        self.moves = 0
        self.matched_pairs = 0
        self.first_card = None
        self.second_card = None
        self.waiting = False
        self.time_elapsed = 0
        self.timer_running = False
        self.timer_id = None

        # Создание интерфейса
        self.create_widgets()
        self.new_game()

    def create_widgets(self):
        """Создает элементы интерфейса."""
        # Верхняя панель (Статистика)
        top_frame = tk.Frame(self.root, bg="#F8F9FA")
        top_frame.pack(fill="x", padx=20, pady=15)

        self.moves_label = tk.Label(
            top_frame, text="Ходы: 0", font=("Arial", 12, "bold"), bg="#F8F9FA", fg="#202124"
        )
        self.moves_label.pack(side="left")

        self.time_label = tk.Label(
            top_frame, text="Время: 00:00", font=("Arial", 12, "bold"), bg="#F8F9FA", fg="#202124"
        )
        self.time_label.pack(side="right")

        # Игровое поле (Сетка 4x4)
        self.board_frame = tk.Frame(self.root, bg="#F8F9FA")
        self.board_frame.pack(padx=20, pady=10)

        self.buttons = []
        for i in range(16):
            btn = tk.Button(
                self.board_frame,
                text="",
                font=("Arial", 18, "bold"),
                width=4,
                height=2,
                bg="#FFFFFF",
                fg="#1A73E8",
                activebackground="#E8F0FE",
                relief="groove",
                command=lambda i=i: self.on_card_click(i)
            )
            row = i // 4
            col = i % 4
            btn.grid(row=row, column=col, padx=5, pady=5)
            self.buttons.append(btn)

        # Кнопка перезапуска
        restart_btn = tk.Button(
            self.root, text="Новая игра", font=("Arial", 12, "bold"),
            bg="#1A73E8", fg="white", command=self.new_game
        )
        restart_btn.pack(pady=10)

    def new_game(self):
        """Начинает новую игру."""
        # Остановка старого таймера, если он был
        if self.timer_id:
            self.root.after_cancel(self.timer_id)
            self.timer_id = None

        self.moves = 0
        self.matched_pairs = 0
        self.first_card = None
        self.second_card = None
        self.waiting = False
        self.time_elapsed = 0
        self.timer_running = False

        self.update_moves_label()
        self.time_label.config(text="Время: 00:00")

        # Генерация поля (8 пар символов)
        symbols = ['A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'] * 2
        random.shuffle(symbols)

        # Настройка кнопок
        for i, btn in enumerate(self.buttons):
            btn.config(text="", state="normal", bg="#FFFFFF", relief="groove")
            # Сохраняем скрытое значение в атрибуте кнопки
            btn.hidden_value = symbols[i]

    def on_card_click(self, index):
        """Обработка клика по карточке."""
        btn = self.buttons[index]

        # Игнорируем клик, если ждем закрытия, или карточка уже открыта
        if self.waiting or btn["state"] == "disabled" or btn == self.first_card:
            return

        # Запускаем таймер при первом ходе
        if not self.timer_running:
            self.timer_running = True
            self.update_timer()

        # Открываем карточку
        btn.config(text=btn.hidden_value, state="disabled", bg="#E8F0FE")

        if not self.first_card:
            self.first_card = btn
        else:
            self.second_card = btn
            self.moves += 1
            self.update_moves_label()
            self.check_match()

    def check_match(self):
        """Проверяет, совпали ли карточки."""
        if self.first_card.hidden_value == self.second_card.hidden_value:
            # Совпали
            self.first_card.config(bg="#D1E7DD", fg="#0F5132")  # Зеленый оттенок
            self.second_card.config(bg="#D1E7DD", fg="#0F5132")
            self.first_card = None
            self.second_card = None
            self.matched_pairs += 1

            if self.matched_pairs == 8:
                self.win_game()
        else:
            # Не совпали (ждем 1 секунду)
            self.waiting = True
            self.root.after(1000, self.close_cards)

    def close_cards(self):
        """Закрывает несовпавшие карточки."""
        if self.first_card:
            self.first_card.config(text="", state="normal", bg="#FFFFFF")
        if self.second_card:
            self.second_card.config(text="", state="normal", bg="#FFFFFF")
        
        self.first_card = None
        self.second_card = None
        self.waiting = False

    def update_timer(self):
        """Обновляет таймер каждую секунду."""
        if not self.timer_running:
            return
            
        self.time_elapsed += 1
        minutes = self.time_elapsed // 60
        seconds = self.time_elapsed % 60
        self.time_label.config(text=f"Время: {minutes:02d}:{seconds:02d}")
        
        self.timer_id = self.root.after(1000, self.update_timer)

    def update_moves_label(self):
        """Обновляет счетчик ходов."""
        self.moves_label.config(text=f"Ходы: {self.moves}")

    def win_game(self):
        """Вызывается при победе."""
        self.timer_running = False
        if self.timer_id:
            self.root.after_cancel(self.timer_id)
            
        msg = f"Вы выиграли!\nХодов: {self.moves}\nВремя: {self.time_label.cget('text').split(': ')[1]}"
        messagebox.showinfo("Победа!", msg)


if __name__ == "__main__":
    root = tk.Tk()
    app = MemoryGame(root)
    root.mainloop()