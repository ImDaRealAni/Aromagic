#include <algorithm>
#include <stdexcept>

#include "Magic/Molecule.hpp"

Atom* Molecule::AddAtom(Element element, Vector3D position) {
    auto atom = std::make_unique<Atom>(m_nextUid++, element, position);
    Atom* ptr = atom.get();
    m_atoms.push_back(std::move(atom));

    // Initialize an empty adjacency list for this new atom
    m_adjacencyList[ptr] = {}; 

    return ptr;
}

Bond* Molecule::AddBond(Atom* a1, Atom* a2, BondOrder order) {
    if (!a1 || !a2 || a1 == a2) {
        throw std::invalid_argument("Invalid atoms for bond creation.");
    }

    auto bond = std::make_unique<Bond>(m_nextUid++, a1, a2, order);
    Bond* ptr = bond.get();

    m_bonds.push_back(std::move(bond));

    // Update adjacency list for BOTH atoms
    m_adjacencyList[a1].push_back(ptr);
    m_adjacencyList[a2].push_back(ptr);

    return ptr;
}

void Molecule::RemoveBond(Bond* bond) {
    if (!bond) return;

    Atom* a1 = bond->GetFirstAtom();
    Atom* a2 = bond->GetSecondAtom();

    // 1. Remove bond from the adjacency list of both atoms
    if (a1 && m_adjacencyList.contains(a1)) {
        std::erase(m_adjacencyList[a1], bond);
    }
    if (a2 && m_adjacencyList.contains(a2)) {
        std::erase(m_adjacencyList[a2], bond);
    }

    // 2. Remove the bond from the master list (this triggers actual memory deletion)
    std::erase_if(m_bonds, [bond](const std::unique_ptr<Bond>& b) {
        return b.get() == bond;
    });
}

void Molecule::RemoveAtom(Atom* atom) {
    if (!atom) return;

    // 1. Safely remove all bonds connected to this atom
    if (m_adjacencyList.contains(atom)) {
        // Copy the list of bonds first, because RemoveBond modifies m_adjacencyList during iteration
        auto bonds_to_remove = m_adjacencyList[atom];
        for (Bond* b : bonds_to_remove) {
            RemoveBond(b);
        }
    }

    // 2. Remove the atom from the adjacency map entirely
    m_adjacencyList.erase(atom);

    // 3. Remove the atom from the master list (triggers memory deletion)
    std::erase_if(m_atoms, [atom](const std::unique_ptr<Atom>& a) {
        return a.get() == atom;
    });
}

const std::vector<Bond*>& Molecule::GetConnectedBonds(Atom* atom) const {
    static const std::vector<Bond*> empty_list;
    auto it = m_adjacencyList.find(atom);
    if (it != m_adjacencyList.end()) {
        return it->second;
    }
    return empty_list;
}