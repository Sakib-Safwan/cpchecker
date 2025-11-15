set -e
g++ act.cpp -o act
g++ test.cpp -o test
g++ brute.cpp -o brute
for((i = 1; i <= 100; ++i)); do
    ./test $i > input_file
    ./act < input_file > myAnswer
    ./brute < input_file > correctAnswer
    diff -Z myAnswer correctAnswer > /dev/null || break
    echo "Passed test: "  $i
done
echo "WA on the following test:"
cat input_file
echo "Your answer is:"
cat myAnswer
echo "Correct answer is:"
cat correctAnswer