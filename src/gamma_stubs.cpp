#include "openmc/simulation.h"

// This file provides stub definitions for symbols from excluded modules
// when building in GAMMA_ONLY mode.
// Only symbols that are NOT already defined inline in headers are provided here.
// Note: mpi namespace stubs are in error.cpp.

#ifdef OPENMC_GAMMA_ONLY

#include "openmc/atomic_mass.h"
#include "openmc/bank.h"
#include "openmc/capi.h"
#include "openmc/chain.h"
#include "openmc/cmfd_solver.h"
#include "openmc/collision_track.h"
#include "openmc/constants.h"
#include "openmc/dagmc.h"
#include "openmc/eigenvalue.h"
#include "openmc/event.h"
#include "openmc/geometry_aux.h"
#include "openmc/hdf5_interface.h"
#include "openmc/material.h"
#include "openmc/mcpl_interface.h"
#include "openmc/mgxs_interface.h"
#include "openmc/ncrystal_interface.h"
#include "openmc/particle.h"
#include "openmc/particle_restart.h"
#include "openmc/plot.h"
#include "openmc/scattdata.h"
#include "openmc/secondary_correlated.h"
#include "openmc/secondary_kalbach.h"
#include "openmc/secondary_nbody.h"
#include "openmc/secondary_thermal.h"
#include "openmc/secondary_uncorrelated.h"
#include "openmc/settings.h"
#include "openmc/state_point.h"
#include "openmc/thermal.h"
#include "openmc/tallies/tally.h"
#include "openmc/track_output.h"
#include "openmc/urr.h"
#include "openmc/volume_calc.h"
#include "openmc/weight_windows.h"
#include "openmc/wmp.h"
#include "openmc/xsdata.h"
#include "openmc/random_ray/random_ray.h"
#include "openmc/random_ray/flat_source_domain.h"

namespace openmc {

// ============================================================================
// Global variable definitions (from excluded .cpp files)
// ============================================================================

// atomic_mass.cpp
std::unordered_map<int32_t, double> ATOMIC_MASS;

// chain.cpp
namespace data {
vector<unique_ptr<ChainNuclide>> chain_nuclides;
std::unordered_map<std::string, int> chain_nuclide_map;
} // namespace data

// eigenvalue.cpp
namespace simulation {
array<double, 2> k_sum {0.0, 0.0};
vector<double> entropy;
double keff_generation {1.0};
} // namespace simulation

// volume_calc.cpp
namespace model {
vector<VolumeCalculation> volume_calcs;
} // namespace model

// thermal.cpp
namespace data {
vector<unique_ptr<ThermalScattering>> thermal_scatt;
std::unordered_map<std::string, int> thermal_scatt_map;
} // namespace data

// mgxs_interface.cpp
namespace data {
MgxsInterface mg;
} // namespace data

// weight_windows.cpp
namespace variance_reduction {
vector<unique_ptr<WeightWindows>> weight_windows;
vector<unique_ptr<WeightWindowsGenerator>> weight_windows_generators;
} // namespace variance_reduction

// ============================================================================
// Function stubs - only for functions declared in headers but not defined
// ============================================================================

// atomic_mass.cpp
void read_atomic_masses() {}

// chain.cpp
void read_chain_file_xml() {}
ChainNuclide::ChainNuclide(pugi::xml_node) {}
ChainNuclide::~ChainNuclide() = default;
// DecayPhotonAngleEnergy constructor is inline in chain.h
void DecayPhotonAngleEnergy::sample(double, double&, double&, uint64_t*) const {}
double DecayPhotonAngleEnergy::sample_energy_and_pdf(
  double, double, double&, uint64_t*) const { return 0.0; }

// collision_track.cpp
void collision_track_record(Particle&) {}
void collision_track_reserve_bank() {}
void collision_track_flush_bank() {}

// cmfd_solver.cpp
void free_memory_cmfd() {}

// dagmc.cpp
void check_dagmc_root_univ() {}
void read_dagmc_universes(pugi::xml_node) {}

// eigenvalue.cpp - functions declared as void in eigenvalue.h
void calculate_generation_keff() {}
void calculate_average_keff() {}
void write_eigenvalue_hdf5(hid_t) {}
void read_eigenvalue_hdf5(hid_t) {}
void synchronize_bank() {}
// initialize_source is defined in source.cpp
bool is_beta_effective_or_both() { return false; }
bool is_generation_time_or_both() { return false; }

// event.cpp
void init_event_queues(int64_t) {}
void free_event_queues() {}

// ifp.cpp
void resize_simulation_ifp_banks() {}
void allocate_temporary_vector_ifp(
  vector<vector<int>>& temp_idx, vector<vector<double>>& temp_val) {}
void copy_ifp_data_from_fission_banks(
  int, vector<int>&, vector<double>&) {}
void copy_ifp_data_to_fission_banks(
  const vector<int>*, const vector<double>*) {}
void ifp(const Particle&, int64_t) {}

// mcpl_interface.cpp
vector<SourceSite> mcpl_source_sites(std::string) { return {}; }
void write_mcpl_source_point(const char*, span<SourceSite>,
  const vector<int64_t>&) {}
void write_mcpl_collision_track(const char*, span<CollisionTrackSite>,
  const vector<int64_t>&) {}
bool is_mcpl_interface_available() { return false; }
void initialize_mcpl_interface_if_needed() {}

// mgxs_interface.cpp
void MgxsInterface::init() {}
void MgxsInterface::read_header(const std::string&) {}
void set_mg_interface_nuclides_and_temps() {}
void put_mgxs_header_data_to_globals() {}
void mark_fissionable_mgxs_materials() {}

// mgxs.cpp - Mgxs class method stubs
int Mgxs::get_temperature_index(double) const { return 0; }
int Mgxs::get_angle_index(const Direction&) const { return 0; }
double Mgxs::get_xs(MgxsType, int, const int*, const double*,
  const int*, int, int) { return 0.0; }
void Mgxs::calculate_xs(Particle&) {}

// ncrystal_interface.cpp
NCrystalMat::NCrystalMat(const std::string& cfg) : cfg_(cfg) {}
double NCrystalMat::xs(const Particle&) const { return 0.0; }
void NCrystalMat::scatter(Particle&) const {}
void ncrystal_update_micro(double, NuclideMicroXS&) {}

// particle_restart.cpp
void run_particle_restart() {}

// plot.cpp
void free_memory_plot() {}
void read_plots_xml() {}
void read_plots_xml(pugi::xml_node) {}

// random_ray
void openmc_finalize_random_ray() {}
// openmc_run_random_ray is defined outside namespace below (extern "C")

// RandomRay static members
double RandomRay::distance_active_ {0.0};
double RandomRay::distance_inactive_ {0.0};
unique_ptr<Source> RandomRay::ray_source_;
RandomRaySourceShape RandomRay::source_shape_ {RandomRaySourceShape::FLAT};
RandomRaySampleMethod RandomRay::sample_method_ {RandomRaySampleMethod::PRNG};

// FlatSourceDomain static members
bool FlatSourceDomain::volume_normalized_flux_tallies_ {false};
bool FlatSourceDomain::adjoint_ {false};
double FlatSourceDomain::diagonal_stabilization_rho_ {0.0};
std::unordered_map<int, vector<std::pair<Source::DomainType, int>>>
  FlatSourceDomain::mesh_domain_map_;
RandomRayVolumeEstimator FlatSourceDomain::volume_estimator_ {
  RandomRayVolumeEstimator::NAIVE};

// scattdata.cpp
void convert_legendre_to_tabular(ScattDataLegendre&, ScattDataTabular&, int) {}
// 2-parameter overload called from xsdata.cpp
void convert_legendre_to_tabular(ScattDataLegendre&, ScattDataTabular&) {}
void ScattDataLegendre::init(
  const tensor::Tensor<int>&, const tensor::Tensor<int>&,
  const double_2dvec&, const double_3dvec&) {}
void ScattDataLegendre::combine(
  const vector<ScattData*>&, const vector<double>&) {}
void ScattDataLegendre::update_max_val() {}
double ScattDataLegendre::calc_f(int, int, double) { return 0.0; }
void ScattDataLegendre::sample(int, int&, double&, double&, uint64_t*) {}
tensor::Tensor<double> ScattDataLegendre::get_matrix(size_t) { return {}; }
void ScattDataHistogram::init(
  const tensor::Tensor<int>&, const tensor::Tensor<int>&,
  const double_2dvec&, const double_3dvec&) {}
void ScattDataHistogram::combine(
  const vector<ScattData*>&, const vector<double>&) {}
double ScattDataHistogram::calc_f(int, int, double) { return 0.0; }
void ScattDataHistogram::sample(int, int&, double&, double&, uint64_t*) {}
tensor::Tensor<double> ScattDataHistogram::get_matrix(size_t) { return {}; }
void ScattDataTabular::init(
  const tensor::Tensor<int>&, const tensor::Tensor<int>&,
  const double_2dvec&, const double_3dvec&) {}
void ScattDataTabular::combine(
  const vector<ScattData*>&, const vector<double>&) {}
double ScattDataTabular::calc_f(int, int, double) { return 0.0; }
void ScattDataTabular::sample(int, int&, double&, double&, uint64_t*) {}
tensor::Tensor<double> ScattDataTabular::get_matrix(size_t) { return {}; }

// thermal.cpp
void free_memory_thermal() {}
ThermalScattering::ThermalScattering(hid_t, const vector<double>&) {}
void ThermalScattering::calculate_xs(
  double, double, int*, double*, double*, uint64_t*) const {}
bool ThermalScattering::has_nuclide(const char*) const { return false; }
ThermalData::ThermalData(hid_t) {}
void ThermalData::calculate_xs(double, double*, double*) const {}
void ThermalData::sample(
  const NuclideMicroXS&, double, double*, double*, uint64_t*) const {}

// track_output.cpp
void open_track_file() {}
void close_track_file() {}
bool check_track_criteria(const Particle&) { return false; }
void add_particle_track(Particle&) {}
void write_particle_track(Particle&) {}
void finalize_particle_track(Particle&) {}

// urr.cpp
UrrData::UrrData(hid_t) {}
bool UrrData::has_negative() const { return false; }

// volume_calc.cpp
void free_memory_volume() {}
VolumeCalculation::VolumeCalculation(pugi::xml_node) {}
vector<VolumeCalculation::Result> VolumeCalculation::execute() const
{ return {}; }
void VolumeCalculation::to_hdf5(
  const std::string&, const vector<Result>&) const {}

// plot.cpp - model::plots and model::plotter_seed definitions
namespace model {
vector<unique_ptr<PlottableInterface>> plots;
uint64_t plotter_seed {1};
} // namespace model

// weight_windows.cpp
void free_memory_weight_windows() {}
void finalize_variance_reduction() {}
WeightWindows::WeightWindows(int32_t) {}
WeightWindows::WeightWindows(pugi::xml_node) {}
WeightWindows::~WeightWindows() = default;
WeightWindows* WeightWindows::create(int32_t) { return nullptr; }
WeightWindows* WeightWindows::from_hdf5(hid_t, const std::string&) { return nullptr; }
void WeightWindows::set_id(int32_t) {}
void WeightWindows::set_energy_bounds(span<const double>) {}
void WeightWindows::set_mesh(const std::unique_ptr<Mesh>&) {}
void WeightWindows::set_mesh(const Mesh*) {}
void WeightWindows::set_mesh(int32_t) {}
void WeightWindows::set_defaults() {}
void WeightWindows::allocate_ww_bounds() {}
void WeightWindows::update_weights(const Tally*, const std::string&,
  double, double, WeightWindowUpdateMethod) {}
void WeightWindows::to_hdf5(hid_t) const {}
std::pair<bool, WeightWindow> WeightWindows::get_weight_window(const Particle&) const
{ return {false, {}}; }
std::array<int, 2> WeightWindows::bounds_size() const { return {0, 0}; }
void WeightWindows::set_bounds(const tensor::Tensor<double>&, const tensor::Tensor<double>&) {}
void WeightWindows::set_bounds(const tensor::Tensor<double>&, double) {}
void WeightWindows::set_bounds(span<const double>, span<const double>) {}
void WeightWindows::set_bounds(span<const double>, double) {}
void WeightWindows::set_particle_type(ParticleType) {}
WeightWindowsGenerator::WeightWindowsGenerator(pugi::xml_node) {}
void WeightWindowsGenerator::update() const {}
void WeightWindowsGenerator::create_tally() {}
void apply_weight_windows(Particle&) {}
void apply_weight_window(Particle&, WeightWindow) {}
std::pair<bool, WeightWindow> search_weight_window(const Particle&)
{ return {false, {}}; }

// wmp.cpp
void read_multipole_data(int) {}
WindowedMultipole::WindowedMultipole(hid_t) {}
std::tuple<double, double, double> WindowedMultipole::evaluate(
  double, double) const { return {0.0, 0.0, 0.0}; }
std::tuple<double, double, double> WindowedMultipole::evaluate_deriv(
  double, double) const { return {0.0, 0.0, 0.0}; }

// Secondary distributions - constructor stubs (take hid_t)
CorrelatedAngleEnergy::CorrelatedAngleEnergy(hid_t) {}
void CorrelatedAngleEnergy::sample(double, double&, double&, uint64_t*) const {}
double CorrelatedAngleEnergy::sample_energy_and_pdf(
  double, double, double&, uint64_t*) const { return 0.0; }

KalbachMann::KalbachMann(hid_t) {}
void KalbachMann::sample(double, double&, double&, uint64_t*) const {}
void KalbachMann::sample_params(double, double&, double&, double&, uint64_t*) const {}
double KalbachMann::sample_energy_and_pdf(
  double, double, double&, uint64_t*) const { return 0.0; }

NBodyPhaseSpace::NBodyPhaseSpace(hid_t) {}
void NBodyPhaseSpace::sample(double, double&, double&, uint64_t*) const {}
double NBodyPhaseSpace::sample_energy(double, uint64_t*) const { return 0.0; }
double NBodyPhaseSpace::sample_energy_and_pdf(
  double, double, double&, uint64_t*) const { return 0.0; }

UncorrelatedAngleEnergy::UncorrelatedAngleEnergy(hid_t) {}
void UncorrelatedAngleEnergy::sample(double, double&, double&, uint64_t*) const {}
double UncorrelatedAngleEnergy::sample_energy_and_pdf(
  double, double, double&, uint64_t*) const { return 0.0; }

// UFS stubs
double ufs_get_weight(const Particle&) { return 1.0; }
void ufs_count_sites() {}

// collision_mg stub
void collision_mg(Particle&) {}

// openmc_get_keff
extern "C" int openmc_get_keff(double* k_combined)
{
  k_combined[0] = simulation::keff;
  k_combined[1] = 0.0;
  return 0;
}

} // namespace openmc

#endif // OPENMC_GAMMA_ONLY

// extern "C" functions must be outside any namespace
// These are declared in capi.h and called from main.cpp
#ifdef OPENMC_GAMMA_ONLY
extern "C" {

int openmc_plot_geometry() { return 0; }
int openmc_calculate_volumes() { return 0; }
void openmc_run_random_ray() {}

} // extern "C"
#endif // OPENMC_GAMMA_ONLY
