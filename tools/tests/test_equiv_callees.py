"""tools.equiv.callees: which result registers a statically known callee never writes."""
from tools.equiv.callees import A1, F0, V0, V1, keep_mask_of, keep_masks

JR_RA, NOP = 0x03E00008, 0
ADDIU_V0 = 0x24020001      # addiu $v0, $zero, 1
ADDU_V1 = 0x00001821       # addu $v1, $zero, $zero
ADDIU_A1 = 0x24050001      # addiu $a1, $zero, 1
ADDIU_T0 = 0x24080001      # addiu $t0, $zero, 1
MTC1_F0 = 0x44800000       # mtc1 $zero, $f0
JAL = 0x0C000040
BEQ = 0x10000001


class Image:
    def __init__(self, words):
        self.words = words

    def function(self, vaddr, size):
        return self.words, {}


def test_a_stub_leaves_every_register_alone():
    assert keep_mask_of([JR_RA, NOP], 0x08000000) == V0 | V1 | A1 | F0


def test_each_written_register_is_removed():
    assert keep_mask_of([ADDIU_V0, JR_RA, NOP], 0) == V1 | A1 | F0
    assert keep_mask_of([ADDU_V1, JR_RA, NOP], 0) == V0 | A1 | F0
    assert keep_mask_of([ADDIU_A1, JR_RA, NOP], 0) == V0 | V1 | F0
    assert keep_mask_of([MTC1_F0, JR_RA, NOP], 0) == V0 | V1 | A1
    assert keep_mask_of([ADDIU_T0, JR_RA, NOP], 0) == V0 | V1 | A1 | F0  # other registers do not matter here


def test_a_write_in_the_delay_slot_counts():
    assert keep_mask_of([JR_RA, ADDIU_V0], 0) == V1 | A1 | F0


def test_anything_but_straight_line_leaf_code_gets_nothing():
    assert keep_mask_of([JAL, NOP, JR_RA, NOP], 0) == 0
    assert keep_mask_of([BEQ, NOP, JR_RA, NOP], 0) == 0
    assert keep_mask_of([ADDIU_T0], 0) == 0  # no return within the words
    assert keep_mask_of([JR_RA], 0) == 0  # no delay slot
    assert keep_mask_of([JR_RA, JR_RA], 0) == 0  # a jump in the delay slot
    assert keep_mask_of([0x03E00009, NOP], 0) == 0  # jalr: not `jr $ra`
    assert keep_mask_of([0xFFFFFFFF, JR_RA, NOP], 0) == 0  # not an instruction


def test_masks_for_the_static_targets_of_the_original():
    code = ("equiv_orig_call(rt, ctx, 0x08000010u); goto L_08000004;\n"
            "equiv_orig_call(rt, ctx, 0x08000020u); return;\n"
            "equiv_orig_call(rt, ctx, jump_target); return;\n")
    plain = Image([JR_RA, NOP])
    assert keep_masks(None, code, plain, (0, 0)) == {0x08000010: 15, 0x08000020: 15}
    assert keep_masks(None, code, plain, (0x08000020, 0x08000030)) == {0x08000010: 15}  # an import stub writes v0
    assert keep_masks(None, code, Image([JAL, NOP, JR_RA, NOP]), (0, 0)) == {}


def test_a_target_outside_the_text_gets_nothing():
    class Broken:
        def function(self, vaddr, size):
            raise ValueError("outside")
    assert keep_masks(None, "equiv_orig_call(rt, ctx, 0x08000010u);", Broken(), (0, 0)) == {}
