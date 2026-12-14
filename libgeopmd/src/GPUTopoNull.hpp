/*
 * Copyright (c) 2015 - 2026 Intel Corporation
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef GPUTOPONULL_HPP_INCLUDE
#define GPUTOPONULL_HPP_INCLUDE

#include <cstdint>
#include <vector>
#include <set>

#include "GPUTopo.hpp"

namespace geopm
{
    class GPUTopoNull : public GPUTopo
    {
        public:
            GPUTopoNull() = default ;
            virtual ~GPUTopoNull() = default;
            [[nodiscard]] int num_gpu(void) const override;
            [[nodiscard]] int num_gpu(int domain_type) const override;
            [[nodiscard]] std::set<int> cpu_affinity_ideal(int gpu_idx) const override;
            [[nodiscard]] std::set<int> cpu_affinity_ideal(int domain_type, int gpu_idx) const override;
    };
}
#endif
