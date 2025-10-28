echo "Building Motor MCU (STM32F4)"
cmake -B build/stm32 
cmake --build build/stm32 -j4
echo "Finished Building"
