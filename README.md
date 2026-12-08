# Lab 6: Linux Kernel Debugging (`BUG_ON`, `Oops`, `objdump`, `gdb`)

Лабораторна робота №6 з дисципліни «Архітектура комп'ютерів. Частина 2» (НТУУ «КПІ ім. Ігоря Сікорського»).

- Заміна перевірки параметра `count > 10` на макрос `BUG_ON(count > 10)`.
- Примусова симуляція відмови `kmalloc()` (`item = NULL`) на 5-й ітерації (`idx == 4`) у функції `record_event()`.
- Налаштування `Makefile` для збереження `hello.ko.unstripped` та очищення відлагоджувальної інформації (`strip -g`).
- Перевірка секцій модуля у `/sys/module/hello/sections/` та пошук місця аварії (`record_event+0x40`, `strd r0, [r2], #8`) за допомогою `objdump` та `gdb`.
