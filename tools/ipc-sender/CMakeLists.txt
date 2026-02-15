add_executable(technorino-ipc main.cpp)
target_link_libraries(technorino-ipc PRIVATE
    Boost::headers
    Threads::Threads
)
if(LIBRT)
    target_link_libraries(technorino-ipc PRIVATE ${LIBRT})
endif()
install(TARGETS technorino-ipc DESTINATION bin)
