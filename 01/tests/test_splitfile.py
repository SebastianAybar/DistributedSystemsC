#!/usr/bin/env python3
import pexpect

TEST_SUITE = "splitfile tests"

EXPECTED_OUTPUT = ""

try:
    EXPECTED_OUTPUT = 'Usage: '
    child = pexpect.spawn('./splitfile')
    child.expect(EXPECTED_OUTPUT, timeout=1)
    child = pexpect.spawn('./splitfile adfasdfasdasdfasdfas')
    child.expect(EXPECTED_OUTPUT, timeout=1)

    with open("splitfile.txt", "r", encoding="ascii") as f:
        EXPECTED_OUTPUT = f.read().strip()
    child = pexpect.spawn('./splitfile concatenatedfile.txt')
    child.expect(pexpect.EOF, timeout=1)
    program_output = child.before.decode().strip()

    if program_output == EXPECTED_OUTPUT:
        print(f"{TEST_SUITE}: SUCCESS!")
    else:
        print(f"Expected: {EXPECTED_OUTPUT}")
        print(f"Got: {program_output}")
except (pexpect.exceptions.EOF, pexpect.exceptions.TIMEOUT):
    print(f"{TEST_SUITE}: FAILURE: End of output found before expected output "\
            "('{EXPECTED_OUTPUT}') was found")
