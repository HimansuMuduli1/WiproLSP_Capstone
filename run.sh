filename="fileExp.cpp"
output="app"

echo "Compiling $filename..."
g++ -std=c++17 -Wall "$filename" -o "$output"

if [ $? -eq 0 ]; then
    echo "Running program..."
    ./"$output"
else
    echo "Compilation failed!"
fi
