# Character, Battle and Inventory Testing

## Requirements

- Linux or WSL
- Bash
- GCC with C++17 support

## Running the Tests

From the project root, execute:

    ./tests/run_unit_tests.sh

The script compiles and runs all three unit test suites.
Temporary executable files are automatically removed.

## Test Coverage

### Character System

- Character health boundaries
- Player progression
- Potion healing and consumption
- Item pickups and attribute changes
- Defeated player behavior

### Battle System

- Normal attacks and claw attacks
- Charged enemy attacks
- Guarding and damage calculation
- Lethal attacks
- Battle turn progression
- Defeated character behavior

### Inventory System

- Initial inventory state
- Potion collection and consumption
- Chest collection and weapon upgrades
- Empty inventory handling
- Mixed inventory operations

## Expected Results

    All entity tests passed!
    All battle tests passed!
    All inventory tests passed!
    === All unit tests passed! ===

If compilation or an assertion fails, the script stops
and returns a non-zero exit status.

## Scope

These tests verify the character, battle and inventory
logic independently of the graphical interface.

The test runner does not modify the game source code.
