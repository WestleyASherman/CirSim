
pkg_check_modules(GTKMM gtkmm-3.0)

add_executable(cirsim_window main_window.cpp
        all_pos_drawing.cpp all_pos_drawing.h
        application.cpp application.h
        grid_count_plot.cpp grid_count_plot.h
        grid_plot.cpp grid_plot.h
        mouse_region.cpp mouse_region.h
        plot.cpp plot.h
        plot_factory.cpp plot_factory.h
        pos_drawing.cpp pos_drawing.h
        rgb_color.cpp rgb_color.h
        screenshot_request.cpp screenshot_request.h
        screenshot_requests.cpp screenshot_requests.h
        sim_to_pix.cpp sim_to_pix.h
        window.cpp window.h
        animation_requests.cpp animation_requests.h
)

target_include_directories(cirsim_window PUBLIC ${GTKMM_INCLUDE_DIRS})

target_link_libraries(cirsim_window PUBLIC cirsim_core ${GTKMM_LIBRARIES})
