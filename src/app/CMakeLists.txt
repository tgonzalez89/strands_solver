add_library(app STATIC)

target_sources(app
    PUBLIC
        app.hpp
    PRIVATE
        app.cpp
)

target_link_libraries(app
   PUBLIC
       project_warnings
)

target_compile_features(app PUBLIC cxx_std_23)
