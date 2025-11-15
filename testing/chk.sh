# set -e

# Build everything
g++ act.cpp    -o act
g++ test.cpp   -o test
g++ brute.cpp  -o brute
g++ checker.cpp -o checker

for ((i = 1; i <= 100; ++i)); do
    ./test "$i" > input_file
    ./act    < input_file > myAnswer
    ./brute  < input_file > correctAnswer

    if ./checker > checker_log; then
        echo "Passed test: $i"
    else
        echo "WA on test $i"
        echo "Input:";          cat input_file
        echo "Your Answer:";    cat myAnswer
        echo "Correct Answer:"; cat correctAnswer
        cat checker_log
        exit 1
    fi
done

echo "All 100 tests passed 🎉"