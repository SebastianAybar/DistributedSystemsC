#!/usr/bin/env python3
import pexpect

TEST_SUITE = "helloworld tests"

child = pexpect.spawn('./helloworld')
try:
    result = child.expect('Hello World!\r\n', timeout=1)
    print("%s: SUCCESS!" % TEST_SUITE)
except (pexpect.exceptions.EOF, pexpect.exceptions.TIMEOUT):
    print("%s: FAILURE: End of output found before expected output was "\
            "found" % TEST_SUITE)
