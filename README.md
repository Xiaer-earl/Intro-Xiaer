# Xiaer Introduction 

Perkenalan diri ditulis full pake C++20.

bosen bikin intro yang,jadinya gw iseng bikin perkenalan lewat konsep C++. Gabungin text generation pas compile-time sama animasi ngetik di terminal pakai coroutine.

## Fitur Iseng-iseng
- **C++20 Coroutines**  Custom generator pakai `co_yield`.
- **Compile-time Generation**  Bikin banner perkenalan lewat `constexpr`.
- **Generic Programming**  Output reusable pakai template-based sinks.
- **UTF-8 Iteration**  Parsing UTF-8 code points biar efek ngetiknya mulus (aman buat karakter non-ASCII).
- **Terminal Styling**  Mainin warna teks pakai ANSI escape codes.
- **Typing Animation**  Efek teks muncul perlahan kayak lagi diketik.

## Yang Dibutuhin
- Compiler yang support C++20
- GCC dengan support coroutine
- Terminal yang bisa baca ANSI escape sequence

## Cara Jalanin
```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread main.cpp -o xiaer
./xiaer
