add_subdirectory(app)

add_executable(strands_solver main.cpp)

target_link_libraries(strands_solver
   PRIVATE
       app
)

target_link_libraries(strands_solver
   PRIVATE
       project_warnings
)
