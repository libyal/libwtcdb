#!/bin/sh
# Script that synchronizes the local test data

TESTS_INPUT_DIRECTORY="tests/input"
TEST_SET="public"
TEST_FILES="thumbcache_256.db thumbcache_idx.db"

mkdir -p "${TESTS_INPUT_DIRECTORY}/${TEST_SET}"

for TEST_FILE in ${TEST_FILES}
do
	URL="https://raw.githubusercontent.com/dfirlabs/greendale-specimens/refs/heads/main/wtcdb/student-pc1/${TEST_FILE}"

        FILE="${TESTS_INPUT_DIRECTORY}/${TEST_SET}/${TEST_FILE}"

	if ! curl -L -f -sS --retry 3 --retry-delay 2 -o "${FILE}" "${URL}";
	then
		echo "Unable to download: ${URL}"
		exit 1
	fi
done
