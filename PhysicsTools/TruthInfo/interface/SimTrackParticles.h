// Original author: Felice Pantaleo (CERN) <felice.pantaleo@cern.ch>

#ifndef PhysicsTools_TruthInfo_SimTrackParticles_h
#define PhysicsTools_TruthInfo_SimTrackParticles_h

#include <cstdint>
#include <limits>

#include "SimDataFormats/TruthInfo/interface/Graph.h"
#include "SimDataFormats/TruthInfo/interface/TruthGraph.h"

namespace truth {

  // Calls f(particleId, eventId, trackId) for each particle of the logical graph that has a SimTrack in the raw
  // graph, with the (eventId, Geant4 track id) by which a PCaloHit or a PSimHit names it.
  template <typename F>
  void forEachSimTrackParticle(Graph const& graph, TruthGraph const& rawGraph, F&& f) {
    for (uint32_t particleId = 0; particleId < graph.nParticles(); ++particleId) {
      auto const& particle = graph.particles()[particleId];
      if (!particle.hasSim() || particle.simNode < 0)
        continue;
      const auto simNode = static_cast<uint32_t>(particle.simNode);
      if (simNode >= rawGraph.nNodes())
        continue;
      auto const& ref = rawGraph.nodeRef(simNode);
      if (ref.kind() != TruthGraph::NodeKind::SimTrack)
        continue;
      const int64_t key = ref.key();
      if (key <= 0 || key > static_cast<int64_t>(std::numeric_limits<uint32_t>::max()))
        continue;
      f(particleId, rawGraph.nodeEventId(simNode), static_cast<uint32_t>(key));
    }
  }

}  // namespace truth

#endif
