# Discovery 3 Fuel Pump Controller

**Русский** · [English](#english) · [Скетч / Arduino sketch](discovery3-fuel-pump-controller.ino)

Мне нужно было слить дизтопливо из бака **Land Rover Discovery 3 2.7 TDV6 (2008)** в канистру. Хотелось использовать штатный подкачивающий насос, но не держать его включённым всё время и не следить за секундомером.

Я подключил **M5StickC Plus2** к релейному модулю. Теперь выбираю количество циклов, а стик сам чередует **8 минут работы и 2 минуты 30 секунд паузы**. На экране видно, какой цикл идёт и сколько времени прошло с начала работы или паузы.

> **Ограничения.** Эти интервалы выбраны для моей машины. Таймер не измеряет температуру насоса, уровень топлива или расход и не гарантирует защиту от перегрева или сухого хода. Надпись «5 л за цикл» на экране — приблизительная оценка. Следите за потоком и канистрой всё время. При утечке, перебоях подачи или заполнении канистры остановите насос и отключите цепь до следующего запуска.

## Как устроен слив

На одном конце шланга я закрепил насадку от насоса, которая открывает ниппель. Под капотом подключил её к сервисному штуцеру для удаления воздуха из **контура низкого давления**. Свободный конец шланга закрепил в канистре для дизтоплива. Когда реле замыкает цепь, штатный насос подаёт топливо из бака по шлангу в канистру.

Работайте с заглушённым двигателем в проветриваемом месте вдали от огня и искр. Используйте защитные очки, шланг и герметичную насадку, рассчитанные на дизтопливо и давление в магистрали. Обычный наконечник для шин может не подойти. Не открывайте магистрали высокого давления.

## Прошивка и подключение

1. В Arduino IDE установите пакет плат M5Stack и библиотеку [M5Unified](https://github.com/m5stack/M5Unified). Откройте [скетч](discovery3-fuel-pump-controller.ino), выберите M5StickC Plus2 и USB-порт. Загрузите прошивку без подключения к автомобилю.
2. Подайте питание на стик от повербанка через USB-C. Подключите одноканальный модуль 5 В с активным низким уровнем и входом, совместимым с логикой 3,3 В. Соедините `GND → GND`, `5V_OUT → VCC`, `G26 → IN`.
3. Сначала проверьте модуль без нагрузки. Контакты **COM и NO** должны быть разомкнуты при включении питания, в ожидании и на паузе. В режиме RUN они замыкаются. **NC** оставьте свободным.
4. На моей машине модуль подключён вместо штатного реле топливного насоса **R8**. На рисунке показан вид сверху после снятия R8. Выделены два крайних гнезда среднего ряда. Перед подключением обесточьте цепь и сверьте силовые контакты со схемой своего автомобиля. Проверьте допустимый пусковой ток двигателя насоса для реле, платы, проводов и клемм. Сохраните штатную защиту цепи. Не подавайте 12 В на стик.

![M5StickC Plus2, модуль реле и колодка R8](M5StickC-R8.png)

## Управление

| Действие | Результат |
| --- | --- |
| Кнопка **B** в ожидании | Выбор числа циклов по кругу — **1, 2, 4, 6** |
| Кнопка **A** в ожидании | Запуск с первого цикла |
| Кнопка **A** во время RUN или PAUSE | Остановка программы. Следующий запуск начнётся с первого цикла |
| Один сигнал | Насос выключен, началась пауза |
| Десять сигналов | Последняя пауза закончилась, программа завершается |

Например, при выборе **2 циклов** насос работает 8 минут, отдыхает 2 минуты 30 секунд и повторяет этот цикл ещё раз. Всего получается **16 минут работы за 21 минуту**. Затем звучат финальные сигналы ещё 15 секунд. Во время звуковых сигналов скетч не опрашивает кнопки, насос уже выключен.

После работы обесточьте цепь, снимите модуль, верните R8 на место и проверьте герметичность штуцера. Длительность этапов и варианты выбора задаются в скетче переменными `WORK_TIME`, `REST_TIME` и `cycleList`.

---

## English

[Русский](#discovery-3-fuel-pump-controller) · [Arduino sketch](discovery3-fuel-pump-controller.ino)

I needed to transfer diesel from the tank of my **2008 Land Rover Discovery 3 2.7 TDV6** into a fuel can. I wanted to use the factory lift pump without running it continuously or watching a stopwatch.

The **M5StickC Plus2** controls a relay. I select the number of cycles, and the controller runs the pump for **8 minutes**, then switches it off for **2 minutes 30 seconds**. The screen shows the current cycle and elapsed time in the current stage.

> **Limits.** I chose these intervals for my vehicle. The timer cannot detect overheating, low fuel or loss of flow. It cannot prevent dry running or guarantee pump protection. The 5 L per cycle shown on screen is an estimate. Stay with the vehicle and monitor the hose and can. If fuel leaks, flow becomes intermittent or the can reaches its fill limit, stop the pump and isolate the circuit before it can restart.

### Fuel transfer

I fitted a pump chuck to one end of a hose. The chuck opens the valve on the **low-pressure fuel bleed port** under the bonnet. I secured the other end in a diesel can. When the relay closes, the in-tank pump sends diesel through the hose into the can.

Keep the engine off and work in a ventilated area away from flames and sparks. Wear eye protection. Use a leak-tight fitting and hose rated for diesel and the line pressure. A standard tyre chuck may be unsuitable. Leave the high-pressure fuel lines closed.

### Firmware and wiring

1. Install the M5Stack board package and [M5Unified](https://github.com/m5stack/M5Unified) in Arduino IDE. Open the [sketch](discovery3-fuel-pump-controller.ino), select M5StickC Plus2 and the USB port, then upload with the vehicle disconnected.
2. Power the stick from a USB-C power bank. Use a single-channel 5 V active-low relay module with a 3.3 V compatible input. Wire `GND → GND`, `5V_OUT → VCC` and `G26 → IN`.
3. Bench-test the module without a load. **COM and NO** must stay open at power-up, in idle and during PAUSE. They close during RUN. Leave **NC** disconnected.
4. On my vehicle the module replaces the factory **R8 fuel pump relay**. The diagram shows the socket from above with R8 removed. The two outer positions in the middle row are highlighted. Isolate the circuit and verify the load terminals against your vehicle wiring diagram. Check the relay, board, wiring and terminals against the pump motor's starting current. Retain the factory fuse protection. Keep 12 V away from the stick.

![Power bank, M5StickC Plus2, relay module and R8 socket viewed from above](M5StickC-R8.png)

### Controls

| Action | Result |
| --- | --- |
| **B** while idle | Cycle through **1, 2, 4 or 6** cycles |
| **A** while idle | Start at cycle 1 |
| **A** during RUN or PAUSE | Stop the program. The next run starts at cycle 1 |
| One beep | Pump off, rest period starts |
| Ten beeps | Final rest period complete |

For example, **2 cycles** give **16 minutes of pumping over 21 minutes**, including both rest periods. The final beeps take another 15 seconds. The sketch does not poll buttons during beeps. The pump is already off at that point.

After use, isolate the circuit, remove the module, refit R8 and check the bleed port for leaks. To change the intervals or cycle options, edit `WORK_TIME`, `REST_TIME` and `cycleList` in the sketch.
