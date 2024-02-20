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
        usr_msg_error.cpp usr_msg_error.h
        config.cpp
        config.h
        configs.cpp
        configs.h
        initial_configs.cpp
        initial_configs.h
        application.cpp
        application.h
        simulation.cpp
        simulation.h
        mpf_util.cpp
        mpf_util.h
        sim_mover.cpp
        sim_mover.h
        mov/mov_finder.cpp
        mov/mov_finder.h
        col/col_apply_env.cpp
        col/col_apply_env.h
        col/col_next.cpp
        col/col_next.h
        col/col_none.cpp
        col/col_none.h
        sim_counter.cpp
        sim_counter.h
        sim_texter.cpp
        sim_texter.h
        screenshot_request.cpp
        screenshot_request.h
        window.cpp
        window.h
        all_pos_drawing.cpp
        all_pos_drawing.h
        mouse_region.cpp
        mouse_region.h
        pos_drawing.cpp
        pos_drawing.h
        sim_to_pix.cpp
        sim_to_pix.h
        screenshot_requests.cpp
        screenshot_requests.h
        entity.cpp
        entity.h
        entity_cfg.cpp
        entity_cfg.h
        cell_cfg.cpp
        cell_cfg.h
        lock_cell_cfg.cpp
        lock_cell_cfg.h
        cell.cpp
        cell.h
        lock_cell.cpp
        lock_cell.h
        cell_dim_cfg.cpp
        cell_dim_cfg.h
        cell_dim.cpp
        cell_dim.h
        entities_by_id.cpp
        entities_by_id.h
        lock_timer_cfg.cpp
        lock_timer_cfg.h
        time_span.cpp
        time_span.h
        lock_timer.cpp
        lock_timer.h
        lock_grid_cfg.cpp
        lock_grid_cfg.h
        lock_grid.cpp
        lock_grid.h
        atom_cfg.cpp
        atom_cfg.h
        atom.cpp
        atom.h
        cell_atom_cfg.cpp
        cell_atom_cfg.h
        cell_atom.cpp
        cell_atom.h
        grid_atom_cfg.cpp
        grid_atom_cfg.h
        grid_atom.cpp
        grid_atom.h
        vec.cpp
        vec.h
        lock_grid_cell.cpp
        lock_grid_cell.h
        vec_dbl.cpp
        vec_dbl.h
        mov/mov_beyond_wall.cpp
        mov/mov_beyond_wall.h
        col/col_beyond_max.cpp
        col/col_beyond_max.h)
add_executable(cirsim_cmdline main_cmdline.cpp
        usr_msg_error.cpp usr_msg_error.h
        config.cpp
        config.h
        configs.cpp
        configs.h
        initial_configs.cpp
        initial_configs.h
        simulation.cpp
        simulation.h
        mpf_util.cpp
        mpf_util.h
        sim_mover.cpp
        sim_mover.h
        mov/mov_finder.cpp
        mov/mov_finder.h
        col/col_apply_env.cpp
        col/col_apply_env.h
        col/col_next.cpp
        col/col_next.h
        col/col_none.cpp
        col/col_none.h
        sim_counter.cpp
        sim_counter.h
        sim_texter.cpp
        sim_texter.h
        entity.cpp
        entity.h
        entity_cfg.cpp
        entity_cfg.h
        cell_cfg.cpp
        cell_cfg.h
        lock_cell_cfg.cpp
        lock_cell_cfg.h
        cell.cpp
        cell.h
        lock_cell.cpp
        lock_cell.h
        cell_dim_cfg.cpp
        cell_dim_cfg.h
        cell_dim.cpp
        cell_dim.h
        entities_by_id.cpp
        entities_by_id.h
        lock_timer_cfg.cpp
        lock_timer_cfg.h
        time_span.cpp
        time_span.h
        lock_timer.cpp
        lock_timer.h
        lock_grid_cfg.cpp
        lock_grid_cfg.h
        lock_grid.cpp
        lock_grid.h
        atom_cfg.cpp
        atom_cfg.h
        atom.cpp
        atom.h
        cell_atom_cfg.cpp
        cell_atom_cfg.h
        cell_atom.cpp
        cell_atom.h
        grid_atom_cfg.cpp
        grid_atom_cfg.h
        grid_atom.cpp
        grid_atom.h
        vec.cpp
        vec.h
        lock_grid_cell.cpp
        lock_grid_cell.h
        vec_dbl.cpp
        vec_dbl.h
        mov/mov_beyond_wall.cpp
        mov/mov_beyond_wall.h
        col/col_beyond_max.cpp
        col/col_beyond_max.h)
add_executable(cirsim_test main_test.cpp)

target_link_libraries(cirsim_window ${GTKMM_LIBRARIES} ${GMPXX_LIBRARIES})
target_link_libraries(cirsim_cmdline ${GMPXX_LIBRARIES})
