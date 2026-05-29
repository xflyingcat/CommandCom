SET COM_PORT=COM45
sessions\selcom sessions\serial.txt sessions\serial.conf %COM_PORT%
start puttyd.exe -load serial.conf
