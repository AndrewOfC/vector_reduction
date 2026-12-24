/*
 * MIT License
 *
 * Copyright (c) 2026 Andrew Ellis Page
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 * SPDX short identifier: MIT
 */

#include <boost/json.hpp>
#include <iostream>
#include <fstream>
#include <sstream>
#include <generated/build_flags.hpp>
#include "redux.hpp"

using namespace std;

void tag_invoke(boost::json::value_from_tag, boost::json::value& jv, const BenchmarkRecord& record) {
    jv = {
        {"type_name", record.type_name},
        {"sample_count", record.sample_count},
        {"iterations", record.iterations},
        {"thread_count", record.thread_count},
        {"std_reduce_speedup", record.std_reduce_speedup},
        {"std_execution_par_speedup", record.std_execution_par_speedup},
        {"intrinsic_speedup", record.intrinsic_speedup},
        {"std_simd_speedup", record.std_simd_speedup},
        {"std_simple_simd_speedup", record.std_simple_simd_speedup},
        {"std_vararg_speedup", record.std_vararg_speedup},
        {"std_vararg_speedup_simd", record.std_vararg_speedup_simd},
        {"sve_speedup", record.sve_speedup},
        {"cpu_speedup", record.cpu_speedup},
        {"simd_std_speedup", record.simd_std_speedup},
        {"threaded_speedup", record.threaded_speedup},
        {"thread_stride_speedup", record.thread_stride_speedup}
    };
}

BenchmarkRecord tag_invoke(boost::json::value_to_tag<BenchmarkRecord>, const boost::json::value& jv) {
    BenchmarkRecord record;
    record.type_name = boost::json::value_to<std::string>(jv.at("type_name"));
    record.sample_count = static_cast<size_t>(jv.at("sample_count").as_uint64());
    record.iterations = static_cast<size_t>(jv.at("iterations").as_uint64());
    record.std_reduce_speedup = boost::json::value_to<double>(jv.at("std_reduce_speedup"));
    record.intrinsic_speedup = boost::json::value_to<double>(jv.at("intrinsic_speedup"));
    record.std_simd_speedup = boost::json::value_to<double>(jv.at("std_simd_speedup"));
    record.std_simple_simd_speedup = boost::json::value_to<double>(jv.at("std_simple_simd_speedup"));
    record.std_vararg_speedup = boost::json::value_to<double>(jv.at("std_vararg_speedup"));
    record.std_vararg_speedup_simd = boost::json::value_to<double>(jv.at("std_vararg_speedup_simd"));
    record.sve_speedup = boost::json::value_to<double>(jv.at("sve_speedup"));
    record.cpu_speedup = boost::json::value_to<double>(jv.at("cpu_speedup"));
    return record;
}

string get_cpu_info() {
    std::ifstream cpuinfo("/proc/cpuinfo");
    std::string line, cpu_info;
    stringstream cpu_info_stream;

    while (std::getline(cpuinfo, line)) {
        if (line.empty()) {
            break;
        }
        cpu_info_stream << line << '\n';
    }

    return cpu_info_stream.str();
}

void tag_invoke(boost::json::value_from_tag, boost::json::value& jv, const BenchmarkResults& results) {

    boost::json::array arr;

    for (const auto& record : results.records) {
        arr.push_back(boost::json::value_from(record));
    }

    jv = {
        {"simd_size", std::experimental::native_simd<double>::size()},
        {"cpu_name", results.cpu_name},
        {"uuid", results.uuid},
        {"compiler_options", kCompilerFlags},
        {"cpu_info", get_cpu_info()},
        {"machine", results.machine},
        {"time", results.time},
        {"datetime", results.datetime},
        {"records", std::move(arr)},
        {"adhoc", results.adhoc}
    };
}


int save_benchmark_results(const BenchmarkResults& results, const string& filename)
{
    boost::json::value json = boost::json::value_from(results) ;

    if ( filename.empty() )
    {
        cout << "Benchmark Results:" << endl;
        cout << json << endl ;
        return 0 ;
    }

    ofstream s(filename) ;
    s << json ;
    return 0 ;
}
