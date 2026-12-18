# Antarmuka Modul

Ringkasan API publik tiap modul. Sumber kebenaran adalah header di `include/palapa/`. Semua di namespace `palapa::<lapisan>`.

## config

| File | Isi |
|---|---|
| `config/board_pins.hpp` | `pins::k*` (nomor GPIO), polaritas input `k*ActiveHigh`, `kActuatorOutputs`, `static_assert` unik dan tanpa strapping |
| `config/firmware_config.hpp` | `kActuatorOutputsPermitted`, `kLcdI2cElectricallyVerified`, `kSerialBaud`, `kI2cClockHz`, periode kontrol/log/heartbeat, `kInputDebounceMs`, parameter PWM, `kEncoderInternalPullup`, `kEncoderPprMotorShaft` |

## drivers

| Kelas | API | Catatan |
|---|---|---|
| `Debouncer(stableMs)` | `reset(raw, now)`, `bool update(raw, now)` (true bila berubah), `active()` | Murni |
| `DebouncedInput(pin, activeHigh, ms)` | `begin(now)`, `update(now)`, `isActive()`, `activatedThisUpdate()` | Pin `INPUT` (pull-up di PCB) |
| `StatusLed(pin)` | `begin()`, `set(on)`, `toggle()` | Aktif HIGH |
| `BTS7960Driver(rpwm, lpwm, en)` | `bool begin()`, `stop()`, `bool drive(BridgeSide, duty)`, `isEnabled()` | `drive()` mengembalikan false dan `stop()` bila interlock false/belum siap/duty 0. Sisi lawan di-0 dulu |
| `BrushMotorDriver(pwm)` | `bool begin()`, `stop()`, `bool setDuty(duty)`, `duty()` | Terkunci interlock |
| `PumpRelayDriver(pin)` | `begin()`, `off()`, `bool on()`, `isOn()` | Terkunci interlock |
| `EncoderDriver(a, b)` | `begin(internalPullup)`, `count()`, `reset()` | x4, ISR. Satuan = hitungan |
| `quadratureStep(prev, cur)` | `constexpr int8_t` | +1 jika A mendahului B |
| `forceActuatorPinsInactive()` | – | Untuk `initVariant()` |

Duty PWM 0..`kPwmMaxDuty` (10 bit, 1023).

## services

| Kelas | API | Catatan |
|---|---|---|
| `InputService` | `begin(now)`, `update(now)`, `snapshot()` | `InputSnapshot`: `startActive`, `stopActive`, `estopActive`, `limitFrontActive`, `limitBackActive`, `startPressed`, `stopPressed` (sekali per penekanan) |
| `SafetyService` | `update(inputs)`, `reportFault(code)`, `bool requestEstopReset()`, `status()` | `SafetyStatus`: `estopLatched`, `estopInputActive`, `fault`, `actuationAllowed()` |
| `MotionService` | `bool begin()`, `stop()`, `encoderCount()`, `isStopped()` | Belum ada `move*` (mekanik TBD) |
| `CleaningService` | `bool begin()`, `stop()`, `isStopped()` | Belum ada urutan pembersihan (TBD) |

## app

| Kelas | API |
|---|---|
| `StateMachine` | `state()`, `step(StateInputs{estopLatched, faultActive})` |
| `RobotState` | `Boot, Initialization, Idle, Fault, EmergencyStop`, `toString()` |
| `IntervalTimer(ms)` | `bool due(now)`, `setPeriod(ms)` |
| `RobotController` | `begin(now)`, `update(now)` |

## Menambah fitur

- **Gerak/pembersihan:** tambahkan state di `robot_states.hpp` + aturan di `state_machine.cpp` + metode di `MotionService`/`CleaningService`. Perbarui `state_machine.md` dan tes. Tetap panggil `stop()` pada state non-aktif. Jangan membuka `kActuatorOutputsPermitted` tanpa uji bangku (`docs/testing/test_plan.md`).
- **LCD:** tunggu R-03. Lalu buat `LCDDriver` + `DisplayService`, set `kLcdI2cElectricallyVerified` hanya setelah pengukuran.
- **Float switch:** tunggu keputusan hardware (R-12). Tambahkan pin ke `board_pins.hpp`.
