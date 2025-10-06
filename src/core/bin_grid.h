//
// Created by wsherman on 3/9/24.
//

#ifndef CIRSIM_BIN_GRID_H
#define CIRSIM_BIN_GRID_H

#include <vector>
#include "entity.h"
#include "bin_grid_cfg.h"
#include "grid_bin.h"
#include "grid_atom.h"
#include "cell_atom.h"

namespace cirsim {

class BinGrid : public Entity {
public:
    explicit BinGrid(const BinGridCfg& cfg,
                     std::vector<CellAtom*> cell_atoms,
                     std::vector<GridAtom*> grid_atoms);

    ~BinGrid() override;

    [[nodiscard]] std::string GetName() const;

    [[nodiscard]] RelCountType GetRelCountType() const;

    [[nodiscard]] const GridBin& GetTotalBin() const;

    [[nodiscard]] const std::vector<GridBin>& GetAllBins() const;

    [[nodiscard]] GridBin& DecideBin(const Vec& pos);

    [[nodiscard]] GridBin& GetBin(std::size_t index_x, std::size_t index_y);

    [[nodiscard]] std::size_t CalcBinIndex(std::size_t index_x, std::size_t index_y) const;

    [[nodiscard]] std::size_t DecideBinIndexX(const mpf_class& pos_x) const;

    [[nodiscard]] std::size_t DecideBinIndexY(const mpf_class& pos_y) const;

    void CountTimeStep();

    const std::size_t n_cells_x_;
    const std::size_t n_cells_y_;

protected:
    static Vec CalcPosToIndex(const BinGridCfg& cfg);

    static mpf_class CalcPosToIndex(std::size_t n_cells,
                                    const mpf_class& grid_min,
                                    const mpf_class& grid_max);

    static GridBin CreateTotalBin(const BinGridCfg& cfg);

    static std::vector<GridBin> CreateAllBins(const BinGridCfg& cfg);

    const BinGridCfg& bin_grid_cfg_;

    const long max_cell_index_x_;
    const long max_cell_index_y_;
    const Vec grid_min_;
    const Vec grid_max_;
    const Vec pos_to_index_;
    const std::vector<long> grid_lock_iterations_;
    std::vector<CellAtom*> cell_atoms_;
    std::vector<GridAtom*> grid_atoms_;
    GridBin total_bin_;
    std::vector<GridBin> all_bins_;
};

} // namespace cirsim

#endif //CIRSIM_BIN_GRID_H
