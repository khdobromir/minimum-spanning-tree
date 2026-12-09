#include "mst/utility/error.hpp"

#include <algorithm>
#include <array>

namespace mst {

std::string_view error_name(ErrorCode code) {
    using namespace std::string_view_literals;
    constexpr std::array names{
        "missing_file"sv,        "file_unavailable"sv,  "read_error"sv,           "write_error"sv,
        "empty_file"sv,          "invalid_header"sv,    "invalid_vertex_count"sv, "invalid_edge_count"sv,
        "wrong_record_count"sv,  "extra_data"sv,        "invalid_record"sv,       "invalid_number"sv,
        "number_out_of_range"sv, "nonfinite_weight"sv,  "vertex_out_of_range"sv,  "loop"sv,
        "duplicate_edge"sv,      "weight_overflow"sv,   "disconnected"sv,         "invalid_tree"sv,
        "nonminimal_tree"sv,     "combination_limit"sv, "memory_limit"sv,         "invalid_option"sv,
        "invalid_config"sv,      "unsupported_engine"sv};
    static_assert(names.size() == static_cast<std::size_t>(ErrorCode::count));
    const auto index = static_cast<std::size_t>(code);
    return index < static_cast<std::size_t>(ErrorCode::count) ? names[index] : "unknown_error"sv;
}

std::string describe(const Error& error) {
    std::string message{error_name(error.code)};
    std::replace(message.begin(), message.end(), '_', ' ');
    if (!error.detail.empty()) {
        message += ": " + error.detail;
    }
    if (error.line != 0) {
        message += " (line " + std::to_string(error.line) + ", column " + std::to_string(error.column) + ')';
    }
    return message;
}

} // namespace mst
