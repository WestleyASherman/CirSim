
pkg_check_modules(GMPXX gmpxx)

add_library(cirsim_core OBJECT
        atom.cpp atom.h
        atom_cfg.cpp atom_cfg.h
        bin_grid.cpp bin_grid.h
        bin_grid_cfg.cpp bin_grid_cfg.h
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
        col/col_grid_atom_y.cpp col/col_grid_atom_y.h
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
        grid_bin.cpp grid_bin.h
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
        mov/mov_grid_atom_y.cpp mov/mov_grid_atom_y.h
        mov/mov_finder.cpp mov/mov_finder.h
        mtx.cpp mtx.h
        mpf_const.cpp mpf_const.h
        mpf_util.cpp mpf_util.h
        rel_count_type.cpp rel_count_type.h
        sim_counter.cpp sim_counter.h
        sim_mover.cpp sim_mover.h
        sim_texter.cpp sim_texter.h
        simulation.cpp simulation.h
        time_span.cpp time_span.h
        usr_msg_error.cpp usr_msg_error.h
        vec.cpp vec.h
        vec_dbl.cpp vec_dbl.h
)

target_include_directories(cirsim_core
        PUBLIC ${GMPXX_INCLUDE_DIRS}
        INTERFACE .)

target_link_libraries(cirsim_core
        INTERFACE ${GMPXX_LIBRARIES})
