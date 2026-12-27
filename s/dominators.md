# Dominator analysis

So you've got an exhaustive simulator. How does one use it?

Naively looking at global win/loss counts over the tree is useless. You can
have long, dense forests where one player wins most games, but since these
forests are rarely entered, they're not very meaningful despite pumping up
that players' win count.

It might be interesting to see who can achieve the earliest win, but if the
path to get there is unlikely, the value is questionable.

Of course, if *all* wins go to one player, that's a definite signal. This is
unlikely for a meaningful match, but gives us a baseline. Can we do better?
Of what is this the most extreme case? We say a player P_0 *dominates* P_1
if there is some sequence of moves P_0 can make such that, no matter what P_1
does, P_0 always wins. In terms of the game tree, it is necessary and
sufficient that some subtree:

 * shares its root with the full tree, and
 * at each node, there is a move P_0_p can make such that all nodes
     reached through P_0_p are roots of P_0 dominance trees

Put another way:

 * A leaf where P_0 wins is a P_0 dominance tree.
 * A node with a move P_0_p that links to P_0 dominance trees
    is a P_0 dominance tree.
 * If the root of the main tree is a P_0 dominance tree, P_0
    is dominant over the match.

Lemma: For a given game tree, there cannot be two dominators.
Proof: If both P_0 and P_1 dominate, there is a move P_0_p from the root
 such that for all moves P_0_p_1, the resulting node is a P_0
 dominance tree. But if P_1 dominates, there is a move P_1_p from that
 same root such that for all moves P_1_p_0, the resulting node is
 a P_1 dominance tree. But there exists at least one node in common,
 and since a node cannot be both dominance trees, there is a contradiction.

Lemma: Every match has zero dominators, or one.
Proof: We just showed there cannot be two, or the root node would
 have to be both types of dominance tree.

This makes sense looking at the leaves: every leaf is either a P_0
dominance tree (if P_1 lost), a P_1 dominance tree (if P_0 lost), or
none (mutual KO).

Lemma: If a tree never terminates in a win for some player P_x (our extreme
 case from earlier), that tree cannot be x-dominant.
Proof: For the tree to be x-dominant, there would have to be some path
 from the root to a leaf which is x-dominant. But such a leaf would represent
 a win for P_x, and is thus a contradiction.

Lemma: Even if a tree never terminates in a win for some player P_x (our extreme
 case from earlier), that tree can lack a dominator.
Proof: Consider a tree where only one leaf L is P_y dominant (a win for P_y), and
 all the others have no dominator (mutual KOs). The parent of L via P_y_p
 has multiple edges P_y_p, and since all other leaves are non-dominant, these
 edges must reach non-dominant trees. In that case, L is not dominant, since
 there is a move P_x can make which leads to mutual KO. L can then be considered
 a leaf for its parent node, and we iterate up.

So, while generating our game tree, we need return from each recursive call one
of three values: { ∅, P_0, P_1 }. If we want to generate an actual dominant
sequence of moves (there might be more than one such sequence, but they are all
for the same player), we also need return the move P_n_p, but we can determine
the dominating player.

At the parent, we then unify these results to synthesize our own return value.
Pseudocode:

// three moves with which each player can dominate, initialized to 0. each time
// we invalidate one, set it to true. using OR. at the end of the node, only
// one player should have any false values left (a player might have more than
// one, but two players can never both have one).
```
bool dom[2][3]{};
dom[0][0] |=
switch(sim(p0-fast, p1-fast)){
    case P_0: dom[1][0] = true; break;
    case P_1: dom[0][0] = true; break;
    default: dom[0][0] = dom[1][0] = true;
}
switch(sim(p0-fast, p1-charged1)){
    case P_0: dom[1][1] = true; break;
    case P_1: dom[0][0] = true; break;
    default: dom[0][0] = dom[1][1] = true;
}
switch(sim(p0-fast, p1-charged2)){
    case P_0: dom[1][2] = true; break;
    case P_1: dom[0][0] = true; break;
    default: dom[0][0] = dom[1][2] = true;
}
switch(sim(p0-charged1, p1-fast)){
    case P_0: dom[1][0] = true; break;
    case P_1: dom[0][1] = true; break;
    default: dom[0][1] = dom[1][0] = true;
}
switch(sim(p0-charged1, p1-charged1)){
    case P_0: dom[1][1] = true; break;
    case P_1: dom[0][1] = true; break;
    default: dom[0][1] = dom[1][1] = true;
}
switch(sim(p0-charged1, p1-charged2)){
    case P_0: dom[1][2] = true; break;
    case P_1: dom[0][1] = true; break;
    default: dom[0][1] = dom[1][2] = true;
}
switch(sim(p0-charged2, p1-fast)){
    case P_0: dom[1][0] = true; break;
    case P_1: dom[0][2] = true; break;
    default: dom[0][2] = dom[1][0] = true;
}
switch(sim(p0-charged2, p1-charged1)){
    case P_0: dom[1][1] = true; break;
    case P_1: dom[0][1] = true; break;
    default: dom[0][2] = dom[1][1] = true;
}
switch(sim(p0-charged2, p1-charged2)){
    case P_0: dom[1][2] = true; break;
    case P_1: dom[0][2] = true; break;
    default: dom[0][2] = dom[1][2] = true;
}
bool fdom[2]{};
if(!dom[0][0] || !dom[0][1] || !dom[0][2]){
    fdom[0] = true;
}
if(!dom[1][0] || !dom[1][1] || !dom[1][2]){
    fdom[1] = true;
}
if(fdom[0] && fdom[1]){
    throw("dual dominators"); // FIXME should never happen
}else if(fdom[0]){
    return P_0;
}else if(fdom[1]){
    return P_1;
}
return ∅;
```
