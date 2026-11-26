# Запускает программу на примере и сравнивает вывод с эталоном.
execute_process(
  COMMAND ${EXE}
  INPUT_FILE ${INPUT}
  OUTPUT_VARIABLE actual
  RESULT_VARIABLE rc)

if(NOT rc EQUAL 0)
  message(FATAL_ERROR "transport_catalogue завершилась с кодом ${rc}")
endif()

file(READ ${EXPECTED} expected)
string(REPLACE "\r\n" "\n" actual "${actual}")
string(REPLACE "\r\n" "\n" expected "${expected}")

if(NOT actual STREQUAL expected)
  message(FATAL_ERROR "Вывод отличается от examples/output.json")
endif()
