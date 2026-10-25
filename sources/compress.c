#include <system/adeline.h>
#include "lzss.h"

/*
 * compress.asm's half of lzss.c's LZ77: the binary tree of the strings
 * of the window, tree[], its root's larger child at TREE_ROOT, each node
 * the string at the window's index of the node.
 */

enum
{
	Nodebytes = 12,	/* a node's bytes in the assembly's tree[] */
};

/* compress.asm's Match_Length: the longest match AddString has found */
static U32	Match_Length;

/*
 * Replace_Node is compress.asm Replace_Node: node new in old's place in
 * the tree, old taken out.
 */
static void
Replace_Node(long new, long old)
{
	long parent;

	parent = tree[old].parent;
	if (tree[parent].smaller_child == old)
		tree[parent].smaller_child = new;
	else
		tree[parent].larger_child = new;
	tree[new].parent = tree[old].parent;
	tree[new].larger_child = tree[old].larger_child;
	tree[new].smaller_child = tree[old].smaller_child;
	tree[old].parent = UNUSED;
	if (tree[new].smaller_child != UNUSED)
		tree[tree[new].smaller_child].parent = new;
	if (tree[new].larger_child != UNUSED)
		tree[tree[new].larger_child].parent = new;
}

/*
 * the value Replace_Node leaves in EAX, which DeleteString returns: the
 * offset in the assembly's tree[] of the last child of new it set the
 * parent of, else UNUSED
 */
static long
replacedeax(long new)
{
	if (tree[new].larger_child != UNUSED)
		return tree[new].larger_child*Nodebytes;
	if (tree[new].smaller_child != UNUSED)
		return tree[new].smaller_child*Nodebytes;
	return UNUSED;
}

/*
 * AddString is compress.asm AddString: the string at Current_position
 * added to the tree, the length of the longest match it meets on its
 * way down returned, LOOK_AHEAD_SIZE bytes at most, the last such
 * match's node in Match_position. The new string's node takes the place
 * of a match of LOOK_AHEAD_SIZE bytes.
 */
int
AddString(void)
{
	long cur, test, *child;
	U32 i;
	int delta;

	cur = Current_position;
	test = tree[TREE_ROOT].larger_child;
	Match_Length = 0;
	for (;;) {
		delta = 0;
		for (i = 0; i < LOOK_AHEAD_SIZE; i++) {
			delta = window[MOD_WINDOW(cur + i)] - window[MOD_WINDOW(test + i)];
			if (delta != 0)
				break;
		}
		if (i >= Match_Length) {
			Match_Length = i;
			Match_position = test;
			if (i >= LOOK_AHEAD_SIZE) {
				Replace_Node(cur, test);
				return Match_Length;
			}
		}
		if (delta >= 0)
			child = &tree[test].larger_child;
		else
			child = &tree[test].smaller_child;
		if (*child == UNUSED)
			break;
		test = *child;
	}
	*child = cur;
	tree[cur].parent = test;
	tree[cur].larger_child = UNUSED;
	tree[cur].smaller_child = UNUSED;
	return Match_Length;
}

/*
 * Find_Next_Node is compress.asm Find_Next_Node: the node before node,
 * the largest of its smaller subtree.
 */
static long
Find_Next_Node(long node)
{
	long next;

	next = tree[node].smaller_child;
	while (tree[next].larger_child != UNUSED)
		next = tree[next].larger_child;
	return next;
}

/*
 * Contract_Node is compress.asm Contract_Node: old taken out of the
 * tree, its child new, which may be UNUSED, in its place.
 */
static void
Contract_Node(long new, long old)
{
	long parent;

	parent = tree[old].parent;
	tree[old].parent = UNUSED;
	if (new != UNUSED)
		tree[new].parent = parent;
	if (tree[parent].larger_child == old)
		tree[parent].larger_child = new;
	else
		tree[parent].smaller_child = new;
}

/*
 * DeleteString is compress.asm DeleteString: node p taken out of the
 * tree, if it is in. Its value is what the assembly leaves in EAX: p
 * where p is out, as the game calls it with p in EAX, the child that
 * takes p's place, or the offset Replace_Node leaves.
 */
int
DeleteString(int p)
{
	long next;

	if (tree[p].parent == UNUSED)
		return p;
	if (tree[p].larger_child == UNUSED) {
		next = tree[p].smaller_child;
		Contract_Node(next, p);
		return next;
	}
	if (tree[p].smaller_child == UNUSED) {
		next = tree[p].larger_child;
		Contract_Node(next, p);
		return next;
	}
	next = Find_Next_Node(p);
	DeleteString(next);
	Replace_Node(next, p);
	return replacedeax(next);
}
