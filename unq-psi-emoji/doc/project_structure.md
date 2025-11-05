# Project Structure (Mermaid)

- **Scope**
- Excluded: `build/`, `logs/`.
- Root files shown selectively.

```mermaid
flowchart TD
  root[unq-psi-emoji]

  %% top-level
  root --> CMakeLists["CMakeLists.txt"]
  root --> README["README.md"]
  root --> QUICK_START["QUICK_START.md"]
  root --> AGENTS["AGENTS.md"]

  %% directories
  root --> config
  root --> doc
  root --> scripts
  root --> src
  root --> test
  root --> tests

  %% config
  subgraph config [config]
    config_client["client.toml"]
    config_servers["servers.toml"]
  end

  %% doc
  subgraph doc [doc]
    doc_design["design.md"]
    doc_ecommerce["ecommerce_case.md"]
    doc_paper["paper.md"]
  end

  %% scripts
  subgraph scripts [scripts]
    scripts_quick["quick_run.sh"]
    scripts_demo["run_toml_demo.sh"]
  end

  %% src
  subgraph src [src]
    src_client[client]
    src_common[common]
    src_mpc[mpc]
    src_server[server]
  end

  %% src/client
  subgraph src_client [src/client]
    c_main["main.cpp"]
    c_engine["client_engine.cpp"]
  end

  %% src/common
  subgraph src_common [src/common]
    common_cuckoo["cuckoo.hpp"]
    common_emoji["emoji_hash.hpp"]
    common_logger["logger.hpp"]
    common_network["network.hpp"]
    common_toml["toml_min.hpp"]
  end

  %% src/mpc
  subgraph src_mpc [src/mpc]
    mpc_cmp["cmp.hpp"]
    mpc_shamir["shamir.hpp"]
  end

  %% src/server
  subgraph src_server [src/server]
    s_main["main.cpp"]
    s_engine["server_engine.cpp"]
    s_he_dummy["he_dummy.hpp"]
  end

  %% test (singular)
  subgraph test [test]
    test_demo["demo_data.hpp"]
  end

  %% tests (plural)
  subgraph tests [tests]
    tests_bench[benchmark]
    tests_scripts[scripts]
    tests_unit[unit]
  end

  %% tests/benchmark
  subgraph tests_bench [tests/benchmark]
    bench_readme["README.md"]
    bench_plot["plot_results.py"]
    bench_quick_cpp["quick_test.cpp"]
    bench_perf_cpp["performance_comparison.cpp"]
    bench_run["run_benchmark.sh"]
    bench_results["benchmark_results/"]
  end

  %% tests/benchmark/benchmark_results
  subgraph bench_results [tests/benchmark/benchmark_results]
    bench_tex["latex_table.tex"]
    bench_csv["quick_test.csv"]
  end

  %% tests/scripts
  subgraph tests_scripts [tests/scripts]
    tests_run_integ["run_integration.sh"]
  end

  %% tests/unit
  subgraph tests_unit [tests/unit]
    tests_test_common["test_common.cpp"]
  end
```
