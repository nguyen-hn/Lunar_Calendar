add_executable(test_calendar test_calendar.cpp)
target_link_libraries(test_calendar PRIVATE lunar)
add_test(NAME calendar COMMAND test_calendar)

add_executable(test_tiet_khi test_tiet_khi.cpp)
target_link_libraries(test_tiet_khi PRIVATE lunar)
add_test(NAME tiet_khi COMMAND test_tiet_khi)

add_executable(test_leap_month test_leap_month.cpp)
target_link_libraries(test_leap_month PRIVATE lunar)
add_test(NAME leap_month COMMAND test_leap_month)

# Đỏ cho tới khi to_solar kiểm ngày 30 của tháng thiếu
add_executable(test_lunar_day30 test_lunar_day30.cpp)
target_link_libraries(test_lunar_day30 PRIVATE lunar)
add_test(NAME lunar_day30 COMMAND test_lunar_day30)
