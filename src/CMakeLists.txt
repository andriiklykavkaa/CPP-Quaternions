add_executable( SaaSApp
    main.cpp
    )

target_compile_features(SaaSApp PRIVATE cxx_std_20)

target_compile_definitions(SaaSApp PRIVATE "SAAS_TARGET")
target_compile_definitions(SaaSApp PRIVATE 
    "SAAS_DATA_ROOT=\"${CMAKE_CURRENT_SOURCE_DIR}/../data\""
)