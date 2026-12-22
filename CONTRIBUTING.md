# Contributing

`python tests/host.py` needs only g++. It compiles one line at a time for each chip and reads what the compiler says. `tests/board.sh` does the same with arduino-cli and the real cores.

**A new chip** is one block in `src/WrongPin.h`. Please link the page of the datasheet, and add a few cases to `tests/host.py`: a pin that is fine and one for each thing that is not.

**A new message** says what is wrong in the words of a beginner, and what to do instead.

A pin that is reported although it works is worse than one that is missed. If that happens to you, open an issue with the board and what is connected.
