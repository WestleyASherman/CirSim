cmake_minimum_required(VERSION 3.27)
project(cirsim)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_FLAGS_RELEASE "-O2")

find_package(PkgConfig)
pkg_check_modules(GTKMM gtkmm-3.0)
pkg_check_modules(GMPXX gmpxx)
include_directories(${GTKMM_INCLUDE_DIRS} ${GMPXX_INCLUDE_DIRS})
link_directories(${GTKMM_LIBRARY_DIRS} ${GMPXX_LIBRARY_DIRS})

add_executable(cirsim_window main_window.cpp
        all_pos_drawing.cpp all_pos_drawing.h
        application.cpp application.h
        atom.cpp atom.h
        atom_cfg.cpp atom_cfg.h
        cell.cpp cell.h
        cell_atom.cpp cell_atom.h
        cell_atom_cfg.cpp cell_atom_cfg.h
        cell_cfg.cpp cell_cfg.h
        cell_dim.cpp cell_dim.h
        cell_dim_cfg.cpp cell_dim_cfg.h
        col/col_apply_env.cpp col/col_apply_env.h
        col/col_beyond_max.cpp col/col_beyond_max.h
        col/col_cell_atom_piston.cpp col/col_cell_atom_piston.h
        col/col_grid_atom_x.cpp col/col_grid_atom_x.h
        col/col_next.cpp col/col_next.h
        col/col_none.cpp col/col_none.h
        col/col_vel_pair.cpp col/col_vel_pair.h
        config.cpp config.h
        configs.cpp configs.h
        grid_atom.cpp grid_atom.h
        grid_atom_cfg.cpp grid_atom_cfg.h
        entities_by_id.cpp entities_by_id.h
        entity.cpp entity.h
        entity_cfg.cpp entity_cfg.h
        initial_configs.cpp initial_configs.h
        lock_cell.cpp lock_cell.h
        lock_cell_cfg.cpp lock_cell_cfg.h
        lock_grid.cpp lock_grid.h
        lock_grid_cfg.cpp lock_grid_cfg.h
        lock_grid_cell.cpp lock_grid_cell.h
        lock_timer.cpp lock_timer.h
        lock_timer_cfg.cpp lock_timer_cfg.h
        mov/mov_beyond_wall.cpp mov/mov_beyond_wall.h
        mov/mov_cell_atom_piston.cpp mov/mov_cell_atom_piston.h
        mov/mov_finder.cpp mov/mov_finder.h
        mov/mov_grid_atom_x.cpp mov/mov_grid_atom_x.h
        mouse_region.cpp mouse_region.h
        mpf_const.cpp mpf_const.h
        mpf_util.cpp mpf_util.h
        pos_drawing.cpp pos_drawing.h
        screenshot_request.cpp screenshot_request.h
        screenshot_requests.cpp screenshot_requests.h
        sim_counter.cpp sim_counter.h
        sim_mover.cpp sim_mover.h
        sim_texter.cpp sim_texter.h
        sim_to_pix.cpp sim_to_pix.h
        simulation.cpp simulation.h
        time_span.cpp time_span.h
        usr_msg_error.cpp usr_msg_error.h
        vec.cpp vec.h
        vec_dbl.cpp vec_dbl.h
        window.cpp window.h
        mov/mov_grid_atom_y.cpp
        mov/mov_grid_atom_y.h
        col/col_grid_atom_y.cpp
        col/col_grid_atom_y.h
        bin_grid.cpp
        bin_grid.h
        grid_bin.cpp
        grid_bin.h
        bin_grid_cfg.cpp
        bin_grid_cfg.h
        grid_plot.cpp
        grid_plot.h
        grid_count_plot.cpp
        grid_count_plot.h
        plot.cpp
        plot.h
        plot_factory.cpp
        plot_factory.h
        rgb_color.cpp
        rgb_color.h
        mtx.cpp
        mtx.h
)
add_executable(cirsim_cmdline main_cmdline.cpp
        atom.cpp atom.h
        atom_cfg.cpp atom_cfg.h
        cell.cpp cell.h
        cell_atom.cpp cell_atom.h
        cell_atom_cfg.cpp cell_atom_cfg.h
        cell_cfg.cpp cell_cfg.h
        cell_dim.cpp cell_dim.h
        cell_dim_cfg.cpp cell_dim_cfg.h
        col/col_apply_env.cpp col/col_apply_env.h
        col/col_beyond_max.cpp col/col_beyond_max.h
        col/col_cell_atom_piston.cpp col/col_cell_atom_piston.h
        col/col_grid_atom_x.cpp col/col_grid_atom_x.h
        col/col_next.cpp col/col_next.h
        col/col_none.cpp col/col_none.h
        col/col_vel_pair.cpp col/col_vel_pair.h
        config.cpp config.h
        configs.cpp configs.h
        entities_by_id.cpp entities_by_id.h
        entity.cpp entity.h
        entity_cfg.cpp entity_cfg.h
        grid_atom.cpp grid_atom.h
        grid_atom_cfg.cpp grid_atom_cfg.h
        initial_configs.cpp initial_configs.h
        lock_cell.cpp lock_cell.h
        lock_cell_cfg.cpp lock_cell_cfg.h
        lock_grid.cpp lock_grid.h
        lock_grid_cfg.cpp lock_grid_cfg.h
        lock_grid_cell.cpp lock_grid_cell.h
        lock_timer.cpp lock_timer.h
        lock_timer_cfg.cpp lock_timer_cfg.h
        mov/mov_beyond_wall.cpp mov/mov_beyond_wall.h
        mov/mov_cell_atom_piston.cpp mov/mov_cell_atom_piston.h
        mov/mov_grid_atom_x.cpp mov/mov_grid_atom_x.h
        mov/mov_finder.cpp mov/mov_finder.h
        mpf_const.cpp mpf_const.h
        mpf_util.cpp mpf_util.h
        sim_counter.cpp sim_counter.h
        sim_mover.cpp sim_mover.h
        sim_texter.cpp sim_texter.h
        simulation.cpp simulation.h
        time_span.cpp time_span.h
        usr_msg_error.cpp usr_msg_error.h
        vec.cpp vec.h
        vec_dbl.cpp vec_dbl.h
        mov/mov_grid_atom_y.cpp
        mov/mov_grid_atom_y.h
        col/col_grid_atom_y.cpp
        col/col_grid_atom_y.h
        bin_grid.cpp
        bin_grid.h
        grid_bin.cpp
        grid_bin.h
        bin_grid_cfg.cpp
        bin_grid_cfg.h
        mtx.cpp
        mtx.h)
add_executable(cirsim_test main_test.cpp)

target_link_libraries(cirsim_window ${GTKMM_LIBRARIES} ${GMPXX_LIBRARIES})
target_link_libraries(cirsim_cmdline ${GMPXX_LIBRARIES})
