# OpenMC Gamma-Only Build

OpenMC 的精简版本，仅保留伽马能谱生成和效率计算相关功能，可在 Windows 系统上编译。

## 已移除的功能

在 `OPENMC_GAMMA_ONLY=ON` 编译模式下，以下模块被排除：

| 模块 | 说明 |
|------|------|
| 特征值计算 (eigenvalue) | k-effective 迭代 |
| CMFD 求解器 | 确定性加速 |
| 多群截面 (MGXS) | 多群输运 |
| NCrystal | 晶体散射 |
| Random Ray | 随机射线求解器 |
| 衰变链 (chain/depletion) | 燃耗计算 |
| 方差缩减 (weight windows) | 权重窗/MAGIC |
| 热散射 (thermal) | S(α,β) |
| URR 概率表 | 未解共振区 |
| WMP 多极展开 | 窗口多极法 |
| 绘图 (plot) | 几何绘图 |
| 体积计算 (volume) | 随机体积计算 |
| 粒子重启 | 粒子重启动 |
| 事件并行 (event) | 事件并行模式 |
| MPI | 分布式内存并行 |
| DAGMC | CAD 几何 |
| MCPL | 粒子源接口 |

## 保留的核心功能

- 光子输运（Compton 散射、光电效应、对产生、Rayleigh 散射、原子弛豫、轫致辐射）
- 伽马能谱生成（ParticleFilter + EnergyFilter + pulse-height tally）
- 加热计算（heating score）
- 固定源输运模式
- 几何定义（CSG）
- 材料定义
- Tally 系统（所有 filter 和 score 类型）
- HDF5 输入/输出
- OpenMP 共享内存并行
- 脉冲高度谱 (pulse-height)

## Linux/WSL 编译

```bash
# 安装依赖
sudo apt-get update && sudo apt-get install -y g++ cmake libhdf5-dev

# 编译
chmod +x build_linux.sh
./build_linux.sh

# 或手动编译
cmake -B build -DOPENMC_GAMMA_ONLY=ON -DOPENMC_BUILD_TESTS=OFF \
  -DOPENMC_FORCE_VENDORED_LIBS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build -j$(nproc)
```

## Windows 编译 (MSVC + vcpkg)

### 前置条件
1. Visual Studio 2022（含 C++ 桌面开发工作负载）
2. CMake ≥ 3.16
3. [vcpkg](https://vcpkg.io/)

### 编译步骤

```batch
REM 安装 vcpkg 依赖
vcpkg install hdf5:x64-windows xtensor:x64-windows

REM 编译
build_windows.bat C:\path\to\vcpkg
```

或手动编译：

```batch
cmake -B build -G "Visual Studio 17 2022" -A x64 ^
  -DCMAKE_TOOLCHAIN_FILE=C:\vcpkg\scripts\buildsystems\vcpkg.cmake ^
  -DOPENMC_GAMMA_ONLY=ON ^
  -DOPENMC_BUILD_TESTS=OFF ^
  -DOPENMC_FORCE_VENDORED_LIBS=ON ^
  -DCMAKE_BUILD_TYPE=Release

cmake --build build --config Release -j
```

## 关键文件说明

| 文件 | 说明 |
|------|------|
| `CMakeLists.txt` | 构建配置，含 `OPENMC_GAMMA_ONLY` 选项 |
| `src/gamma_stubs.cpp` | 排除模块的 stub 实现 |
| `src/simulation.cpp` | 模拟主循环，已添加 `#ifdef OPENMC_GAMMA_ONLY` 守卫 |
| `src/error.cpp` | 含 MPI namespace stubs |
| `include/openmc/scattdata.h` | 添加了2参数 `convert_legendre_to_tabular` 声明 |
| `vcpkg.json` | Windows 依赖声明 |
| `build_linux.sh` | Linux/WSL 构建脚本 |
| `build_windows.bat` | Windows 构建脚本 |

## 伽马能谱计算示例 (Python API)

```python
import openmc

# 启用光子输运
settings = openmc.Settings()
settings.photon_transport = True
settings.run_mode = 'fixed source'
settings.batches = 10
settings.particles = 100000

# 定义光子源
source = openmc.IndependentSource()
source.space = openmc.stats.Point((0, 0, 0))
source.energy = openmc.stats.Discrete([1.0e6], [1.0])  # 1 MeV
source.particle = 'photon'
settings.source = source

# 伽马能谱 tally
tally = openmc.Tally(name='gamma_spectrum')
tally.filters = [
    openmc.ParticleFilter('photon'),
    openmc.EnergyFilter(openmc.mgxs.GROUP_STRUCTURES['VITAMIN-J-175'])
]
tally.scores = ['flux', 'heating', 'pulse-height']
tallies = openmc.Tallies([tally])

# 运行
model = openmc.Model(settings=settings, tallies=tallies)
model.run()
```

## 恢复完整版本

如需恢复完整 OpenMC 功能，只需将 `OPENMC_GAMMA_ONLY` 设为 `OFF`：

```bash
cmake -B build -DOPENMC_GAMMA_ONLY=OFF ...
```

所有原始源文件和头文件均保留，精简通过条件编译实现。
