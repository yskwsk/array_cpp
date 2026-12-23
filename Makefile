# SPDX-License-Identifier: Apache-2.0

.PHONY: all test test-parentheses test-brackets clean

all:
	$(MAKE) -C parentheses all
	$(MAKE) -C brackets all

test: test-parentheses test-brackets

test-parentheses:
	$(MAKE) -C parentheses test

test-brackets:
	$(MAKE) -C brackets test

clean:
	$(MAKE) -C parentheses clean
	$(MAKE) -C brackets clean
