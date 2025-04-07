#!/usr/bin/env python3
import pexpect

TEST_SUITE = "callby tests"

EXPECTED_OUTPUT = ""

try:
    EXPECTED_OUTPUT = 'Usage: '
    child = pexpect.spawn('./callby')
    child.expect(EXPECTED_OUTPUT, timeout=1)
    child = pexpect.spawn('./callby abc')
    child.expect(EXPECTED_OUTPUT, timeout=1)
    child = pexpect.spawn('./callby 3')
    child.expect(EXPECTED_OUTPUT, timeout=1)
    child = pexpect.spawn('./callby hello world')
    child.expect(EXPECTED_OUTPUT, timeout=1)

    EXPECTED_OUTPUT = "8\r\n8"
    child = pexpect.spawn('./callby 3 5')
    child.expect(EXPECTED_OUTPUT, timeout=1)


    print(f"{TEST_SUITE}: SUCCESS!")
except (pexpect.exceptions.EOF, pexpect.exceptions.TIMEOUT):
    print(f"{TEST_SUITE}: FAILURE: End of output found before expected output "\
            f"({EXPECTED_OUTPUT}) was found")
