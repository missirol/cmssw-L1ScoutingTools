#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <format>
#include <numbers>
#include <numeric>
#include <stdexcept>
#include <utility>

#include "L1ScoutingTools/NTupleAnalysis/interface/L1ScoutSelDiJetAnalysisDriver.h"
#include "L1ScoutingTools/NTupleAnalysis/interface/Utils.h"

L1ScoutSelDiJetAnalysisDriver::L1ScoutSelDiJetAnalysisDriver(const std::string& tfile,
                                                             const std::string& ttree,
                                                             const std::string& outputFilePath,
                                                             const std::string& outputFileMode)
    : L1ScoutSelDiJetAnalysisDriver(outputFilePath, outputFileMode) {
  setInputTTree(tfile, ttree);
}

L1ScoutSelDiJetAnalysisDriver::L1ScoutSelDiJetAnalysisDriver(const std::string& outputFilePath,
                                                             const std::string& outputFileMode)
    : AnalysisDriverBase(outputFilePath, outputFileMode) {}

void L1ScoutSelDiJetAnalysisDriver::init() {
  selectionType_ = std::atoi(getOption("selectionType").c_str());

  if (selectionType_ == 0) {
    maxJetEtaAbs_ = 1.1f;
  } else if (selectionType_ == 1) {
    maxJetEtaAbs_ = 2.8f;
  } else {
    throw std::runtime_error("invalid value of option \"selectionType\": " + std::to_string(selectionType_));
  }

  forTriggerEfficiency_ = bool(std::atoi(getOption("forTriggerEfficiency").c_str()));

  addTH1D("weight", 100, -5, 5);
  addTH1D("eventsProcessed_unwgt", {0, 1});
  addTH1D("eventsProcessed", {0, 1});

  std::vector<float> binEdges_njets(121);
  for (uint idx = 0; idx < binEdges_njets.size(); ++idx) {
    binEdges_njets.at(idx) = idx;
  }

  std::vector<float> binEdges_pt(121);
  for (uint idx = 0; idx < binEdges_pt.size(); ++idx) {
    if (idx == 0) {
      binEdges_pt[idx] = 1.f;
    } else if (idx < 31) {
      binEdges_pt[idx] = idx * 5.f;
    } else if (idx < 51) {
      binEdges_pt[idx] = 150.f + (idx - 30) * 10.f;
    } else if (idx < 81) {
      binEdges_pt[idx] = 350.f + (idx - 50) * 20.f;
    } else if (idx < 96) {
      binEdges_pt[idx] = 950.f + (idx - 80) * 30.f;
    } else if (idx < 108) {
      binEdges_pt[idx] = 1400.f + (idx - 95) * 50.f;
    } else {
      binEdges_pt[idx] = 2000.f + (idx - 107) * 100.f;
    }
  }

  constexpr auto pi_f{std::numbers::pi_v<float>};

  std::vector<float> binEdges_eta(101);
  for (uint idx = 0; idx < binEdges_eta.size(); ++idx) {
    binEdges_eta.at(idx) = -5.f + 0.1f * idx;
  }

  std::vector<float> binEdges_eta2(121);
  for (uint idx = 0; idx < binEdges_eta2.size(); ++idx) {
    binEdges_eta2.at(idx) = -6.f + 0.1f * idx;
  }

  std::vector<float> binEdges_phi(41);
  for (uint idx = 0; idx < binEdges_phi.size(); ++idx) {
    binEdges_phi.at(idx) = pi_f * (0.05f * idx - 1.);
  }

  std::vector<float> const binEdges_mass(
      {0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 130, 150, 170, 190, 210, 230, 250, 270, 300, 400, 500, 600});

  float const cut_minMjj{forTriggerEfficiency_ ? 0.f : 150.f};

  std::vector<float> binEdges_mass2(501);
  for (uint idx = 0; idx < binEdges_mass2.size(); ++idx) {
    binEdges_mass2.at(idx) = cut_minMjj + 1.f * idx;
  }

  std::vector<float> binEdges_deltaRap(161);
  for (uint idx = 0; idx < binEdges_deltaRap.size(); ++idx) {
    binEdges_deltaRap.at(idx) = -8.f + 0.1f * idx;
  }

  std::vector<float> binEdges_deltaEta(161);
  for (uint idx = 0; idx < binEdges_deltaEta.size(); ++idx) {
    binEdges_deltaEta.at(idx) = -8.f + 0.1f * idx;
  }

  std::vector<float> binEdges_deltaPhi(41);
  for (uint idx = 0; idx < binEdges_deltaPhi.size(); ++idx) {
    binEdges_deltaPhi.at(idx) = pi_f * (0.05f * idx - 1.f);
  }

  std::vector<float> binEdges_deltaRapAbs(81);
  for (uint idx = 0; idx < binEdges_deltaRapAbs.size(); ++idx) {
    binEdges_deltaRapAbs.at(idx) = 0.1f * idx;
  }

  std::vector<float> binEdges_deltaEtaAbs(81);
  for (uint idx = 0; idx < binEdges_deltaEtaAbs.size(); ++idx) {
    binEdges_deltaEtaAbs.at(idx) = 0.1f * idx;
  }

  std::vector<float> binEdges_deltaPhiAbs(41);
  for (uint idx = 0; idx < binEdges_deltaPhiAbs.size(); ++idx) {
    binEdges_deltaPhiAbs.at(idx) = pi_f * 0.025f * idx;
  }

  std::vector<float> binEdges_deltaRPrime(81);
  for (uint idx = 0; idx < binEdges_deltaRPrime.size(); ++idx) {
    binEdges_deltaRPrime.at(idx) = 0.05f * idx;
  }

  if (not forTriggerEfficiency_) {
    addTH1D("SelBx_DijetEt30", {0, 1});
  }

  addTH1D("SelBx_l1ScBXsWithCaloTowers", {0, 1});

  // L1T Jets
  addTH1D("L1TJet_passSelBx_passNoSatJets", {0, 1});
  addTH1D("L1TJet_passSelBx_passAnyDiJet", {0, 1});
  addTH1D("L1TJet_passSelBx_passTheDiJet", {0, 1});

  std::vector<std::string> const tags1{"Std", "Cmb"};

  sr_sel_map_.clear();
  std::string const label_mjjcut{"Mjj" + std::to_string(int(cut_minMjj))};
  sr_sel_map_.insert({label_mjjcut, dijetCut(cut_minMjj)});

  std::vector<std::string> tags2{label_mjjcut};

  {
    std::vector<std::pair<std::string, std::pair<std::vector<float>, std::vector<float>>>> categories{
        {"Opt0", {{.0f, .1f, .2f, .3f, .4f, .5f, .6f, .7f, .8f, .9f, 1.0f, 1.1f}, {1.0f, 3.2f}}},
        {"Opt1", {{0.f, 0.5f, 1.f, 1.5f, 2.f}, {2.8f, 3.0f, 3.2f}}},
    };

    for (auto const& cat : categories) {
      auto const& cut_dRap{cat.second.first};
      auto const& cut_dPhi{cat.second.second};

      tags2.reserve(tags2.size() + 1 + (cut_dRap.size() - 1) * (cut_dPhi.size() - 1));

      for (auto ri{1u}; ri < cut_dRap.size(); ++ri) {
        auto const dRapMin{cut_dRap[ri - 1]};
        auto const dRapMax{cut_dRap[ri]};
        assert(dRapMin < dRapMax);

        for (auto pi{1u}; pi < cut_dPhi.size(); ++pi) {
          auto const dPhiMin{cut_dPhi[pi - 1]};
          auto const dPhiMax{cut_dPhi[pi]};
          assert(dPhiMin < dPhiMax);

          auto label{cat.first + "dRap" + std::format("{:.2f}", dRapMin) + "to" + std::format("{:.2f}", dRapMax) +
                     "dPhi" + std::format("{:.2f}", dPhiMin) + "to" + std::format("{:.2f}", dPhiMax)};
          std::replace(label.begin(), label.end(), '.', 'p');

          sr_sel_map_.insert({label, dijetCut(cut_minMjj, dRapMin, dRapMax, dPhiMin, dPhiMax)});

          tags2.emplace_back(label);
        }
      }
    }
  }

  {
    std::vector<std::pair<std::string, std::vector<float>>> categories{
        {"Opt3", {.0f, .3f, .6f, .9f}},
        {"Opt4", {.0f, .2f, .4f, .6f, .8f, 1.f}},
        {"Opt5", {.0f, .1f, .2f, .3f, .4f, .5f, .6f, .7f, .8f, .9f, 1.f}},
    };

    for (auto const& cat : categories) {
      auto const& cut_dRPrime{cat.second};

      tags2.reserve(tags2.size() + cut_dRPrime.size());

      for (auto ri{1u}; ri < cut_dRPrime.size(); ++ri) {
        auto const dRPrimeMin{cut_dRPrime[ri - 1]};
        auto const dRPrimeMax{cut_dRPrime[ri]};
        assert(dRPrimeMin < dRPrimeMax);

        auto label{cat.first + "dRPrime" + std::format("{:.2f}", dRPrimeMin) + "to" +
                   std::format("{:.2f}", dRPrimeMax)};
        std::replace(label.begin(), label.end(), '.', 'p');

        sr_sel_map_.insert({label, dijetCut(cut_minMjj, dRPrimeMin, dRPrimeMax)});

        tags2.emplace_back(label);
      }
    }
  }

  std::vector<std::string> tags3{""};
  if (forTriggerEfficiency_) {
    tags3.reserve(2);
    tags3.emplace_back("PassFilterDijetEt30");
  }

  for (auto const& tag1 : tags1) {
    for (auto const& tag2 : tags2) {
      for (auto const& tag3 : tags3) {
        auto const jet_tag{"L1TJet_" + tag1 + "_" + tag2 + tag3};

        addTH1D(jet_tag + "_nJets30", binEdges_njets);
        addTH1D(jet_tag + "_nJets40", binEdges_njets);
        addTH1D(jet_tag + "_nJets50", binEdges_njets);

        addTH1D(jet_tag + "_J1_pt", binEdges_pt);
        addTH1D(jet_tag + "_J1_eta", binEdges_eta);
        addTH2D(jet_tag + "_J1_eta_phi", binEdges_eta, binEdges_phi);
        addTH1D(jet_tag + "_J1_phi", binEdges_phi);

        addTH1D(jet_tag + "_J2_pt", binEdges_pt);
        addTH1D(jet_tag + "_J2_eta", binEdges_eta);
        addTH2D(jet_tag + "_J2_eta_phi", binEdges_eta, binEdges_phi);
        addTH1D(jet_tag + "_J2_phi", binEdges_phi);

        addTH1D(jet_tag + "_J1J2_pt", binEdges_pt);
        addTH1D(jet_tag + "_J1J2_eta", binEdges_eta2);
        addTH1D(jet_tag + "_J1J2_phi", binEdges_phi);
        addTH1D(jet_tag + "_J1J2_mass", binEdges_mass2);
        addTH1D(jet_tag + "_J1J2_deltaRap", binEdges_deltaRap);
        addTH1D(jet_tag + "_J1J2_deltaRapAbs", binEdges_deltaRapAbs);
        addTH2D(jet_tag + "_J1J2_deltaRapAbs_deltaPhiAbs", binEdges_deltaRapAbs, binEdges_deltaPhiAbs);
        addTH1D(jet_tag + "_J1J2_deltaEta", binEdges_deltaEta);
        addTH1D(jet_tag + "_J1J2_deltaEtaAbs", binEdges_deltaEtaAbs);
        addTH1D(jet_tag + "_J1J2_deltaPhi", binEdges_deltaPhi);
        addTH1D(jet_tag + "_J1J2_deltaPhiAbs", binEdges_deltaPhiAbs);
        addTH1D(jet_tag + "_J1J2_deltaRPrime", binEdges_deltaRPrime);
      }
    }
  }

  // L1S CaloJets
  addTH1D("L1SCaloJet_passSelBx_passNoSatJets", {0, 1});
  addTH1D("L1SCaloJet_passSelBx_passAnyDiJet", {0, 1});
  addTH1D("L1SCaloJet_passSelBx_passTheDiJet", {0, 1});

  std::vector<float> binEdges_energyCorr(101);
  for (uint idx = 0; idx < binEdges_energyCorr.size(); ++idx) {
    binEdges_energyCorr.at(idx) = 0.05 * idx;
  }

  std::vector<float> binEdges_energyFracEm(51);
  for (uint idx = 0; idx < binEdges_energyFracEm.size(); ++idx) {
    binEdges_energyFracEm.at(idx) = 0.02f * idx;
  }

  std::vector<float> binEdges_nConst(61);
  for (uint idx = 0; idx < binEdges_nConst.size(); ++idx) {
    binEdges_nConst.at(idx) = idx;
  }

  for (auto const& tag1 : tags1) {
    for (auto const& tag2 : tags2) {
      for (auto const& tag3 : tags3) {
        auto const jet_tag{"L1SCaloJet_" + tag1 + "_" + tag2 + tag3};

        addTH1D(jet_tag + "_nJets30", binEdges_njets);
        addTH1D(jet_tag + "_nJets40", binEdges_njets);
        addTH1D(jet_tag + "_nJets50", binEdges_njets);

        addTH1D(jet_tag + "_J1_pt", binEdges_pt);
        addTH1D(jet_tag + "_J1_ptUncorr", binEdges_pt);
        addTH1D(jet_tag + "_J1_eta", binEdges_eta);
        addTH2D(jet_tag + "_J1_eta_phi", binEdges_eta, binEdges_phi);
        addTH1D(jet_tag + "_J1_phi", binEdges_phi);
        addTH1D(jet_tag + "_J1_mass", binEdges_mass);
        addTH1D(jet_tag + "_J1_energyCorr", binEdges_energyCorr);
        addTH1D(jet_tag + "_J1_energyFracEm", binEdges_energyFracEm);
        addTH1D(jet_tag + "_J1_nConst", binEdges_nConst);

        addTH1D(jet_tag + "_J2_pt", binEdges_pt);
        addTH1D(jet_tag + "_J2_ptUncorr", binEdges_pt);
        addTH1D(jet_tag + "_J2_eta", binEdges_eta);
        addTH2D(jet_tag + "_J2_eta_phi", binEdges_eta, binEdges_phi);
        addTH1D(jet_tag + "_J2_phi", binEdges_phi);
        addTH1D(jet_tag + "_J2_mass", binEdges_mass);
        addTH1D(jet_tag + "_J2_energyCorr", binEdges_energyCorr);
        addTH1D(jet_tag + "_J2_energyFracEm", binEdges_energyFracEm);
        addTH1D(jet_tag + "_J2_nConst", binEdges_nConst);

        addTH1D(jet_tag + "_J1J2_pt", binEdges_pt);
        addTH1D(jet_tag + "_J1J2_eta", binEdges_eta2);
        addTH1D(jet_tag + "_J1J2_phi", binEdges_phi);
        addTH1D(jet_tag + "_J1J2_mass", binEdges_mass2);
        addTH1D(jet_tag + "_J1J2_deltaRap", binEdges_deltaRap);
        addTH1D(jet_tag + "_J1J2_deltaRapAbs", binEdges_deltaRapAbs);
        addTH2D(jet_tag + "_J1J2_deltaRapAbs_deltaPhiAbs", binEdges_deltaRapAbs, binEdges_deltaPhiAbs);
        addTH1D(jet_tag + "_J1J2_deltaEta", binEdges_deltaEta);
        addTH1D(jet_tag + "_J1J2_deltaEtaAbs", binEdges_deltaEtaAbs);
        addTH1D(jet_tag + "_J1J2_deltaPhi", binEdges_deltaPhi);
        addTH1D(jet_tag + "_J1J2_deltaPhiAbs", binEdges_deltaPhiAbs);
        addTH1D(jet_tag + "_J1J2_deltaRPrime", binEdges_deltaRPrime);
      }
    }
  }
}

bool L1ScoutSelDiJetAnalysisDriver::bxFilterDijetEt30() const {
  // Emulate/re-compute in MC events the decision of
  // the dijet filter of the L1ScoutingSelection stream
  auto const size = this->value<int>("nL1Jet");
  auto const& j_pt = this->array<float>("L1Jet_pt");
  auto const& j_eta = this->array<float>("L1Jet_eta");

  auto njets{0u};
  for (auto idx{0}; idx < size; ++idx) {
    if (j_pt[idx] >= 30.f and std::abs(j_eta[idx]) < 99.9f) {
      ++njets;
      if (njets >= 2u) {
        return true;
      }
    }
  }

  return false;
}

void L1ScoutSelDiJetAnalysisDriver::analyze() {
  bool const isRealData{not this->hasTTreeReaderValue("genWeight")};

  float const wgt{isRealData ? 1.f : this->value<float>("genWeight")};

  H1("weight")->Fill(wgt);
  H1("eventsProcessed_unwgt")->Fill(0.5);
  H1("eventsProcessed")->Fill(0.5, wgt);

  auto const selBx_DijetEt30{(isRealData and not forTriggerEfficiency_) ? this->value<bool>("SelBx_DijetEt30")
                                                                        : bxFilterDijetEt30()};
  if (not forTriggerEfficiency_) {
    if (not selBx_DijetEt30) {
      return;
    }

    H1("SelBx_DijetEt30")->Fill(0.5, wgt);
  }

  auto const selBx_l1ScBXsWithCaloTowers{isRealData ? this->value<bool>("SelBx_l1ScBXsWithCaloTowers") : true};
  if (not selBx_l1ScBXsWithCaloTowers) {
    return;
  }

  H1("SelBx_l1ScBXsWithCaloTowers")->Fill(0.5, wgt);

  std::vector<std::string> finalTags{""};
  if (forTriggerEfficiency_ and selBx_DijetEt30) {
    finalTags.reserve(2);
    finalTags.emplace_back("PassFilterDijetEt30");
  }

  fill_plots_l1tJets(wgt, maxJetEtaAbs_, finalTags);

  fill_plots_l1sCaloJets(wgt, maxJetEtaAbs_, finalTags);
}

void L1ScoutSelDiJetAnalysisDriver::fill_plots_l1tJets(float const wgt,
                                                       float const maxJetEtaAbs,
                                                       std::vector<std::string> const& finalTags) {
  auto const a_size = this->value<int>("nL1Jet");
  auto const& a_pt = this->array<float>("L1Jet_pt");
  auto const& a_eta = this->array<float>("L1Jet_eta");
  auto const& a_phi = this->array<float>("L1Jet_phi");

  std::vector<int> jetIdxs(a_size);
  std::iota(jetIdxs.begin(), jetIdxs.end(), 0);
  std::stable_sort(jetIdxs.begin(), jetIdxs.end(), [&](int const i1, int const i2) { return a_pt[i1] > a_pt[i2]; });

  std::vector<int> sortIdxs{};
  sortIdxs.reserve(a_size);

  auto nSatJets{0u};

  for (auto const idx : jetIdxs) {
    auto const j_pt{a_pt[idx]};

    // Skip L1T Jets with saturated energy
    if (j_pt > 1023.f) {
      ++nSatJets;
      continue;
    }

    auto const j_eta{a_eta[idx]};
    auto const j_absEta{std::abs(j_eta)};

    if (not(j_pt > 30.f and j_absEta < maxJetEtaAbs)) {
      continue;
    }

    sortIdxs.emplace_back(idx);
  }

  if (nSatJets > 0) {
    return;
  }

  H1("L1TJet_passSelBx_passNoSatJets")->Fill(0.5, wgt);

  Jet j1{};
  Jet j2{};

  auto nJets30{0u};
  auto nJets40{0u};
  auto nJets50{0u};

  for (auto const idx : sortIdxs) {
    auto const j_pt{a_pt[idx]};
    auto const j_eta{a_eta[idx]};
    auto const j_phi{a_phi[idx]};

    ++nJets30;

    if (j_pt > 40.f) {
      ++nJets40;
    }

    if (j_pt > 50.f) {
      ++nJets50;
    }

    if (nJets30 == 1) {
      j1.p4 = P4f(j_pt, j_eta, j_phi, 0.f);
      j1.index = idx;
    } else if (nJets30 == 2) {
      j2.p4 = P4f(j_pt, j_eta, j_phi, 0.f);
      j2.index = idx;
    }
  }

  if (nJets30 < 2) {
    return;
  }

  H1("L1TJet_passSelBx_passAnyDiJet")->Fill(0.5, wgt);

  if (j1.index != jetIdxs[0] or j2.index != jetIdxs[1]) {
    return;
  }

  H1("L1TJet_passSelBx_passTheDiJet")->Fill(0.5, wgt);

  for (auto const& djc : sr_sel_map_) {
    for (auto const& tag : finalTags) {
      fill_dijet_plots("L1TJet_Std_" + djc.first + tag, wgt, nJets30, nJets40, nJets50, j1, j2, false, djc.second);
    }
  }

  Jet j1_cmb{j1};
  j1_cmb.index = -1;
  j1_cmb.nConst = 1;

  Jet j2_cmb{j2};
  j2_cmb.index = -1;
  j2_cmb.nConst = 1;

  float const max_jetCmb_deltaR2{1.1f * 1.1f};

  for (auto const idx : sortIdxs) {
    if (idx == j1.index or idx == j2.index) {
      continue;
    }

    auto const j_eta{a_eta[idx]};
    auto const j_phi{a_phi[idx]};

    auto const j1_deltaR2{utils::deltaR2(j1.p4.eta(), j1.p4.phi(), j_eta, j_phi)};
    auto const j2_deltaR2{utils::deltaR2(j2.p4.eta(), j2.p4.phi(), j_eta, j_phi)};

    if (j1_deltaR2 < max_jetCmb_deltaR2 or j2_deltaR2 < max_jetCmb_deltaR2) {
      auto& cmbJet{j1_deltaR2 < j2_deltaR2 ? j1_cmb : j2_cmb};
      auto const j_p4{P4f(a_pt[idx], j_eta, j_phi, 0.f)};
      cmbJet.p4 += j_p4;
      cmbJet.nConst++;
    }
  }

  // After merging, the wide-jet axes can swap in pT ordering: restore J1 = leading
  if (j2_cmb.p4.pt() > j1_cmb.p4.pt()) {
    std::swap(j1_cmb, j2_cmb);
  }

  for (auto const& djc : sr_sel_map_) {
    for (auto const& tag : finalTags) {
      fill_dijet_plots(
          "L1TJet_Cmb_" + djc.first + tag, wgt, nJets30, nJets40, nJets50, j1_cmb, j2_cmb, false, djc.second);
    }
  }
}

void L1ScoutSelDiJetAnalysisDriver::fill_plots_l1sCaloJets(float const wgt,
                                                           float const maxJetEtaAbs,
                                                           std::vector<std::string> const& finalTags) {
  auto const a_size = this->value<int>("nL1CaloJet");
  auto const& a_pt = this->array<float>("L1CaloJet_pt");
  auto const& a_eta = this->array<float>("L1CaloJet_eta");
  auto const& a_phi = this->array<float>("L1CaloJet_phi");
  auto const& a_mass = this->array<float>("L1CaloJet_mass");
  auto const& a_energyCorr = this->array<float>("L1CaloJet_energyCorr");
  auto const& a_energyFracEm = this->array<float>("L1CaloJet_energyFracEm");
  auto const& a_nConst = this->array<int>("L1CaloJet_nConst");
  auto const& a_nConstSatECAL = this->array<uint16_t>("L1CaloJet_nConstSaturatedEnergyECAL");
  auto const& a_nConstSatHCAL = this->array<uint16_t>("L1CaloJet_nConstSaturatedEnergyHCAL");

  std::vector<int> jetIdxs(a_size);
  std::iota(jetIdxs.begin(), jetIdxs.end(), 0);
  std::stable_sort(jetIdxs.begin(), jetIdxs.end(), [&](int const i1, int const i2) { return a_pt[i1] > a_pt[i2]; });

  std::vector<int> sortIdxs{};
  sortIdxs.reserve(a_size);

  auto nSatJets{0u};

  for (auto const idx : jetIdxs) {
    // Skip L1S CaloJets containing at least 1 CaloTower
    // with saturated energy (in either ECAL or HCAL)
    auto const nConstSatECAL{a_nConstSatECAL[idx]};
    auto const nConstSatHCAL{a_nConstSatHCAL[idx]};
    if (nConstSatECAL > 0 or nConstSatHCAL > 0) {
      ++nSatJets;
      continue;
    }

    auto const j_pt{a_pt[idx]};
    auto const j_eta{a_eta[idx]};
    auto const j_absEta{std::abs(j_eta)};

    if (not(j_pt > 30.f and j_absEta < maxJetEtaAbs)) {
      continue;
    }

    // Skip L1S CaloJets with uncorrected-pT above 300 GeV,
    // because JECs are not valid in that phase space
    auto const j_energyCorr{a_energyCorr[idx]};
    if (j_pt > (300.f * j_energyCorr)) {
      continue;
    }

    // Skip L1S CaloJets made out of only 1 CaloTower
    auto const j_nConst{a_nConst[idx]};
    if (j_nConst < 2) {
      continue;
    }

    // Skip L1S CaloJets with very-low or very-high EM-energy-fraction values
    auto const j_energyFracEm{a_energyFracEm[idx]};
    if (not(0.02f < j_energyFracEm and j_energyFracEm < 0.98f)) {
      continue;
    }

    sortIdxs.emplace_back(idx);
  }

  if (nSatJets > 0) {
    return;
  }

  H1("L1SCaloJet_passSelBx_passNoSatJets")->Fill(0.5, wgt);

  Jet j1{};
  Jet j2{};

  auto nJets30{0u};
  auto nJets40{0u};
  auto nJets50{0u};

  for (auto const idx : sortIdxs) {
    auto const j_pt{a_pt[idx]};
    auto const j_eta{a_eta[idx]};
    auto const j_phi{a_phi[idx]};
    auto const j_energyFracEm{a_energyFracEm[idx]};
    auto const j_energyCorr{a_energyCorr[idx]};
    auto const j_nConst{a_nConst[idx]};

    ++nJets30;

    if (j_pt > 40.f) {
      ++nJets40;
    }

    if (j_pt > 50.f) {
      ++nJets50;
    }

    if (nJets30 == 1) {
      j1.p4 = P4f(j_pt, j_eta, j_phi, a_mass[idx]);
      j1.index = idx;
      j1.energyCorr = j_energyCorr;
      j1.energyFracEm = j_energyFracEm;
      j1.nConst = j_nConst;
    } else if (nJets30 == 2) {
      j2.p4 = P4f(j_pt, j_eta, j_phi, a_mass[idx]);
      j2.index = idx;
      j2.energyCorr = j_energyCorr;
      j2.energyFracEm = j_energyFracEm;
      j2.nConst = j_nConst;
    }
  }

  if (nJets30 < 2) {
    return;
  }

  H1("L1SCaloJet_passSelBx_passAnyDiJet")->Fill(0.5, wgt);

  if (j1.index != jetIdxs[0] or j2.index != jetIdxs[1]) {
    return;
  }

  H1("L1SCaloJet_passSelBx_passTheDiJet")->Fill(0.5, wgt);

  for (auto const& djc : sr_sel_map_) {
    for (auto const& tag : finalTags) {
      fill_dijet_plots("L1SCaloJet_Std_" + djc.first + tag, wgt, nJets30, nJets40, nJets50, j1, j2, true, djc.second);
    }
  }

  Jet j1_cmb{j1};
  j1_cmb.index = -1;
  j1_cmb.nConst = 1;

  Jet j2_cmb{j2};
  j2_cmb.index = -1;
  j2_cmb.nConst = 1;

  float const max_jetCmb_deltaR2{1.1f * 1.1f};

  for (auto const idx : sortIdxs) {
    if (idx == j1.index or idx == j2.index) {
      continue;
    }

    auto const j_eta{a_eta[idx]};
    auto const j_phi{a_phi[idx]};

    auto const j1_deltaR2{utils::deltaR2(j1.p4.eta(), j1.p4.phi(), j_eta, j_phi)};
    auto const j2_deltaR2{utils::deltaR2(j2.p4.eta(), j2.p4.phi(), j_eta, j_phi)};

    if (j1_deltaR2 < max_jetCmb_deltaR2 or j2_deltaR2 < max_jetCmb_deltaR2) {
      auto& cmbJet{j1_deltaR2 < j2_deltaR2 ? j1_cmb : j2_cmb};
      auto const cmbJet_energy_old{cmbJet.p4.energy()};
      auto const j_p4{P4f(a_pt[idx], j_eta, j_phi, a_mass[idx])};
      auto const j_energy{j_p4.energy()};
      cmbJet.p4 += j_p4;
      cmbJet.energyCorr = cmbJet.p4.energy() / (cmbJet_energy_old / cmbJet.energyCorr + j_energy / a_energyCorr[idx]);
      cmbJet.energyFracEm =
          (cmbJet_energy_old * cmbJet.energyFracEm + j_energy * a_energyFracEm[idx]) / cmbJet.p4.energy();
      cmbJet.nConst++;
    }
  }

  // After merging, the wide-jet axes can swap in pT ordering: restore J1 = leading
  if (j2_cmb.p4.pt() > j1_cmb.p4.pt()) {
    std::swap(j1_cmb, j2_cmb);
  }

  for (auto const& djc : sr_sel_map_) {
    for (auto const& tag : finalTags) {
      fill_dijet_plots(
          "L1SCaloJet_Cmb_" + djc.first + tag, wgt, nJets30, nJets40, nJets50, j1_cmb, j2_cmb, true, djc.second);
    }
  }
}

void L1ScoutSelDiJetAnalysisDriver::fill_dijet_plots(std::string const& plot_label,
                                                     float const wgt,
                                                     unsigned int const nJets30,
                                                     unsigned int const nJets40,
                                                     unsigned int const nJets50,
                                                     Jet const& j1,
                                                     Jet const& j2,
                                                     bool const fillExtraJetVars,
                                                     dijetCut const& dijet_cut) {
  auto const j1j2_p4{j1.p4 + j2.p4};

  auto const j1j2_mass{j1j2_p4.mass()};

  auto const deltaRap{j1.p4.Rapidity() - j2.p4.Rapidity()};
  auto const deltaEta{j1.p4.eta() - j2.p4.eta()};
  auto const deltaPhi{utils::deltaPhi(j1.p4.phi(), j2.p4.phi())};

  auto const deltaRapAbs{std::abs(deltaRap)};
  auto const deltaEtaAbs{std::abs(deltaEta)};
  auto const deltaPhiAbs{std::abs(deltaPhi)};

  constexpr auto pi_f{std::numbers::pi_v<float>};
  auto const deltaRPrime{std::sqrt(std::pow(deltaRapAbs, 2) + std::pow((deltaPhiAbs - pi_f), 2))};

  if (dijet_cut(j1j2_mass, deltaRapAbs, deltaPhiAbs, deltaRPrime)) {
    H1(plot_label + "_nJets30")->Fill(nJets30, wgt);
    H1(plot_label + "_nJets40")->Fill(nJets40, wgt);
    H1(plot_label + "_nJets50")->Fill(nJets50, wgt);

    H1(plot_label + "_J1_pt")->Fill(j1.p4.pt(), wgt);
    H1(plot_label + "_J1_eta")->Fill(j1.p4.eta(), wgt);
    H2(plot_label + "_J1_eta_phi")->Fill(j1.p4.eta(), j1.p4.phi(), wgt);
    H1(plot_label + "_J1_phi")->Fill(j1.p4.phi(), wgt);

    H1(plot_label + "_J2_pt")->Fill(j2.p4.pt(), wgt);
    H1(plot_label + "_J2_eta")->Fill(j2.p4.eta(), wgt);
    H2(plot_label + "_J2_eta_phi")->Fill(j2.p4.eta(), j2.p4.phi(), wgt);
    H1(plot_label + "_J2_phi")->Fill(j2.p4.phi(), wgt);

    if (fillExtraJetVars) {
      H1(plot_label + "_J1_ptUncorr")->Fill(j1.p4.pt() / j1.energyCorr, wgt);
      H1(plot_label + "_J1_mass")->Fill(j1.p4.mass(), wgt);
      H1(plot_label + "_J1_energyCorr")->Fill(j1.energyCorr, wgt);
      H1(plot_label + "_J1_energyFracEm")->Fill(j1.energyFracEm, wgt);
      H1(plot_label + "_J1_nConst")->Fill(j1.nConst, wgt);

      H1(plot_label + "_J2_ptUncorr")->Fill(j2.p4.pt() / j2.energyCorr, wgt);
      H1(plot_label + "_J2_mass")->Fill(j2.p4.mass(), wgt);
      H1(plot_label + "_J2_energyCorr")->Fill(j2.energyCorr, wgt);
      H1(plot_label + "_J2_energyFracEm")->Fill(j2.energyFracEm, wgt);
      H1(plot_label + "_J2_nConst")->Fill(j2.nConst, wgt);
    }

    H1(plot_label + "_J1J2_pt")->Fill(j1j2_p4.pt(), wgt);
    H1(plot_label + "_J1J2_eta")->Fill(j1j2_p4.eta(), wgt);
    H1(plot_label + "_J1J2_phi")->Fill(j1j2_p4.phi(), wgt);
    H1(plot_label + "_J1J2_mass")->Fill(j1j2_mass, wgt);

    H1(plot_label + "_J1J2_deltaRap")->Fill(deltaRap, wgt);
    H1(plot_label + "_J1J2_deltaEta")->Fill(deltaEta, wgt);
    H1(plot_label + "_J1J2_deltaPhi")->Fill(deltaPhi, wgt);

    H1(plot_label + "_J1J2_deltaRapAbs")->Fill(deltaRapAbs, wgt);
    H2(plot_label + "_J1J2_deltaRapAbs_deltaPhiAbs")->Fill(deltaRapAbs, deltaPhiAbs, wgt);
    H1(plot_label + "_J1J2_deltaEtaAbs")->Fill(deltaEtaAbs, wgt);
    H1(plot_label + "_J1J2_deltaPhiAbs")->Fill(deltaPhiAbs, wgt);

    H1(plot_label + "_J1J2_deltaRPrime")->Fill(deltaRPrime, wgt);
  }
}
