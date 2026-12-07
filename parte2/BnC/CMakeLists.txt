cmake_minimum_required(VERSION 3.10)
# como eu odeio cmake
project(KitBnC)

set(CPLEX_DIR /opt/ibm/ILOG/CPLEX_Studio128)



set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)

add_executable(BnC_run
							src/auxFunctions.cpp
							src/main.cpp
							src/dataFunction.cpp
							src/MyCutCallback.cpp
							src/MyBranchCallback.cpp
							src/NodeInfo.cpp
							src/MyLazyCallback.cpp
							)

target_compile_definitions(BnC_run PRIVATE IL_STD)
target_include_directories(BnC_run PRIVATE
		include
		${CPLEX_DIR}/cplex/include
    ${CPLEX_DIR}/concert/include)
target_link_libraries(BnC_run PRIVATE
        ${CPLEX_DIR}/cplex/lib/x86-64_linux/static_pic/libilocplex.a
        ${CPLEX_DIR}/concert/lib/x86-64_linux/static_pic/libconcert.a
        ${CPLEX_DIR}/cplex/lib/x86-64_linux/static_pic/libcplex.a
        m pthread dl
        )
target_compile_options(BnC_run PRIVATE
		-g
		-O0
		-Wno-ignored-attributes
)
