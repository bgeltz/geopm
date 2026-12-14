/*
 * Copyright (c) 2015 - 2026 Intel Corporation
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef ENVIRONMENT_HPP_INCLUDE
#define ENVIRONMENT_HPP_INCLUDE

#include <string>
#include <vector>
#include <utility>
#include <map>
#include <set>
#include <memory>

#include "geopm_public.h"


namespace geopm
{
    /// @brief Environment class encapsulates all functionality related to
    /// dealing with runtime environment variables.
    class GEOPM_PUBLIC Environment
    {
        public:
            /// @brief Enum for controller launch methods
            ///
            /// The return value from pmpi_ctl() is one of these.
            enum m_ctl_e {
                M_CTL_NONE,
                M_CTL_PROCESS,
                M_CTL_PTHREAD,
            };

            Environment() = default;
            virtual ~Environment() = default;
            [[nodiscard]] virtual std::string report(void) const = 0;
            [[nodiscard]] virtual std::string comm(void) const = 0;
            [[nodiscard]] virtual std::string policy(void) const = 0;
            [[nodiscard]] virtual std::string endpoint(void) const = 0;
            [[nodiscard]] virtual std::string trace(void) const = 0;
            [[nodiscard]] virtual std::string trace_profile(void) const = 0;
            [[nodiscard]] virtual std::string trace_endpoint_policy(void) const = 0;
            [[nodiscard]] virtual std::string profile(void) const = 0;
            [[nodiscard]] virtual std::string frequency_map(void) const = 0;
            [[nodiscard]] virtual std::string agent(void) const = 0;
            [[nodiscard]] virtual std::string trace_signals(void) const = 0;
            [[nodiscard]] virtual std::string report_signals(void) const = 0;
            [[nodiscard]] virtual int max_fan_out(void) const = 0;
            [[nodiscard]] virtual int pmpi_ctl(void) const = 0;
            [[nodiscard]] virtual bool do_policy(void) const = 0;
            [[nodiscard]] virtual bool do_endpoint(void) const = 0;
            [[nodiscard]] virtual bool do_trace(void) const = 0;
            [[nodiscard]] virtual bool do_trace_profile(void) const = 0;
            [[nodiscard]] virtual bool do_trace_endpoint_policy(void) const = 0;
            [[nodiscard]] virtual bool do_profile(void) const = 0;
            [[nodiscard]] virtual int timeout(void) const = 0;
            [[nodiscard]] virtual bool do_ompt(void) const = 0;
            [[nodiscard]] virtual std::string default_config_path(void) const = 0;
            [[nodiscard]] virtual std::string override_config_path(void) const = 0;
            [[nodiscard]] virtual std::string record_filter(void) const = 0;
            [[nodiscard]] virtual bool do_record_filter(void) const = 0;
            [[nodiscard]] virtual bool do_debug_attach_all(void) const = 0;
            [[nodiscard]] virtual bool do_debug_attach_one(void) const = 0;
            [[nodiscard]] virtual bool do_init_control(void) const = 0;
            [[nodiscard]] virtual int debug_attach_process(void) const = 0;
            [[nodiscard]] virtual std::string init_control(void) const = 0;
            [[nodiscard]] virtual double period(double default_period) const = 0;
            [[nodiscard]] virtual int num_proc(void) const = 0;
            [[nodiscard]] virtual bool do_ctl_local(void) const = 0;
            static std::map<std::string, std::string> parse_environment_file(const std::string &env_file_path);
    };

    class GEOPM_PUBLIC EnvironmentImp : public Environment
    {
        public:
            EnvironmentImp();
            EnvironmentImp(const std::string &default_settings_path,
                           const std::string &override_settings_path);
            virtual ~EnvironmentImp() = default;
            [[nodiscard]] std::string report(void) const override;
            [[nodiscard]] std::string comm(void) const override;
            [[nodiscard]] std::string policy(void) const override;
            [[nodiscard]] std::string endpoint(void) const override;
            [[nodiscard]] std::string trace(void) const override;
            [[nodiscard]] std::string trace_profile(void) const override;
            [[nodiscard]] std::string trace_endpoint_policy(void) const override;
            [[nodiscard]] std::string profile(void) const override;
            [[nodiscard]] std::string frequency_map(void) const override;
            [[nodiscard]] std::string agent(void) const override;
            [[nodiscard]] std::string trace_signals(void) const override;
            [[nodiscard]] std::string report_signals(void) const override;
            [[nodiscard]] int max_fan_out(void) const override;
            [[nodiscard]] int pmpi_ctl(void) const override;
            [[nodiscard]] bool do_policy(void) const override;
            [[nodiscard]] bool do_endpoint(void) const override;
            [[nodiscard]] bool do_trace(void) const override;
            [[nodiscard]] bool do_trace_profile(void) const override;
            [[nodiscard]] bool do_trace_endpoint_policy(void) const override;
            [[nodiscard]] bool do_profile() const override;
            [[nodiscard]] int timeout(void) const override;
            static std::set<std::string> get_all_vars(void);
            [[nodiscard]] bool do_ompt(void) const override;
            [[nodiscard]] std::string default_config_path(void) const override;
            [[nodiscard]] std::string override_config_path(void) const override;
            static void parse_environment_file(const std::string &settings_path,
                                               const std::set<std::string> &all_names,
                                               const std::set<std::string> &user_defined_names,
                                               std::map<std::string, std::string> &name_value_map);
            [[nodiscard]] std::string record_filter(void) const override;
            [[nodiscard]] bool do_record_filter(void) const override;
            [[nodiscard]] bool do_debug_attach_all(void) const override;
            [[nodiscard]] bool do_debug_attach_one(void) const override;
            [[nodiscard]] bool do_init_control(void) const override;
            [[nodiscard]] int debug_attach_process(void) const override;
            [[nodiscard]] std::string init_control(void) const override;
            [[nodiscard]] double period(double default_period) const override;
            [[nodiscard]] int num_proc(void) const override;
            [[nodiscard]] bool do_ctl_local(void) const override;
        protected:
            void parse_environment(void);
            [[nodiscard]] bool is_set(const std::string &env_var) const;
            [[nodiscard]] std::string lookup(const std::string &env_var) const;
            const std::set<std::string> m_all_names;
            std::set<std::string> m_user_defined_names;
            std::map<std::string, std::string> m_name_value_map;
            const std::string m_default_config_path;
            const std::string m_override_config_path;
    };

    const Environment GEOPM_PUBLIC &environment(void);
}
#endif
