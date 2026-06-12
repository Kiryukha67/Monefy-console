cmake_minimum_required(VERSION 3.10)
project(MonefyBackend)

add_executable(monefy_server 
    main.cpp 
    storage/CategoryStorage.cpp 
    storage/AccountStorage.cpp 
    storage/TransactionStorage.cpp 
    storage/UserStorage.cpp
    services/TransactionService.cpp
    services/AuthService.cpp
)