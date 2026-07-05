#pragma once

#include <vector>
#include <memory>
#include <unordered_map>

#include "Atom.hpp"
#include "Bond.hpp"

class Molecule
{
private:
    uint64_t m_nextUid = 1;
    std::vector<std::unique_ptr<Atom>> m_atoms;
    std::vector<std::unique_ptr<Bond>> m_bonds;

    // Adjacency List: Maps an Atom to a list of its connected Bonds
    std::unordered_map<Atom*, std::vector<Bond*>> m_adjacencyList;

public:
    Molecule() = default;

    // Graph Construction
    Atom* AddAtom(Element element, Vector3D position = {});
    Bond* AddBond(Atom* a1, Atom* a2, BondOrder order);

    // Graph Deconstruction (Memory Safe)
    void RemoveBond(Bond* bond);
    void RemoveAtom(Atom* atom);

    // Graph Traversal
    [[nodiscard]] const std::vector<Bond*>& GetConnectedBonds(Atom* atom) const;
};