#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "../include/components/Input.hpp"
#include "../include/components/Output.hpp"
#include "../include/components/gates/And.hpp"
#include "../include/components/gates/Or.hpp"
#include "../include/components/gates/Xor.hpp"
#include "../include/components/gates/Not.hpp"
#include "../include/Factory.hpp"
#include "../include/Circuit.hpp"
#include "../include/Parser.hpp"


// ============================================================================
// TESTS INPUT
// ============================================================================

Test(input, can_store_true) {
    nts::Input input;
    input.setValue(nts::True);
    cr_assert_eq(input.compute(1), nts::True);
}

Test(input, can_store_false) {
    nts::Input input;
    input.setValue(nts::False);
    cr_assert_eq(input.compute(1), nts::False);
}

Test(input, default_value_is_undefined) {
    nts::Input input;
    cr_assert_eq(input.compute(1), nts::Undefined);
}

Test(input, throws_on_invalid_pin) {
    nts::Input input;
    cr_assert_throw(input.compute(2), std::out_of_range);
}

// ============================================================================
// TESTS OUTPUT
// ============================================================================

Test(output, can_read_from_input) {
    nts::Input input;
    nts::Output output;
    
    input.setValue(nts::True);
    output.setLink(1, input, 1);
    
    cr_assert_eq(output.compute(1), nts::True);
}

Test(output, returns_undefined_when_not_linked) {
    nts::Output output;
    cr_assert_eq(output.compute(1), nts::Undefined);
}

// ============================================================================
// TESTS AND GATE
// ============================================================================

Test(and_gate, true_and_true_equals_true) {
    nts::Input inputA, inputB;
    nts::And andGate;
    nts::Output output;
    
    inputA.setValue(nts::True);
    inputB.setValue(nts::True);
    andGate.setLink(1, inputA, 1);
    andGate.setLink(2, inputB, 1);
    output.setLink(1, andGate, 3);
    
    cr_assert_eq(output.compute(1), nts::True);
}

Test(and_gate, false_and_true_equals_false) {
    nts::Input inputA, inputB;
    nts::And andGate;
    nts::Output output;
    
    inputA.setValue(nts::False);
    inputB.setValue(nts::True);
    andGate.setLink(1, inputA, 1);
    andGate.setLink(2, inputB, 1);
    output.setLink(1, andGate, 3);
    
    cr_assert_eq(output.compute(1), nts::False);
}

Test(and_gate, false_and_undefined_equals_false) {
    nts::Input inputA, inputB;
    nts::And andGate;
    nts::Output output;
    
    inputA.setValue(nts::False);
    inputB.setValue(nts::Undefined);
    andGate.setLink(1, inputA, 1);
    andGate.setLink(2, inputB, 1);
    output.setLink(1, andGate, 3);
    
    cr_assert_eq(output.compute(1), nts::False);
}

// ============================================================================
// TESTS OR GATE
// ============================================================================

Test(or_gate, true_or_false_equals_true) {
    nts::Input inputA, inputB;
    nts::Or orGate;
    nts::Output output;
    
    inputA.setValue(nts::True);
    inputB.setValue(nts::False);
    orGate.setLink(1, inputA, 1);
    orGate.setLink(2, inputB, 1);
    output.setLink(1, orGate, 3);
    
    cr_assert_eq(output.compute(1), nts::True);
}

Test(or_gate, false_or_false_equals_false) {
    nts::Input inputA, inputB;
    nts::Or orGate;
    nts::Output output;
    
    inputA.setValue(nts::False);
    inputB.setValue(nts::False);
    orGate.setLink(1, inputA, 1);
    orGate.setLink(2, inputB, 1);
    output.setLink(1, orGate, 3);
    
    cr_assert_eq(output.compute(1), nts::False);
}

// ============================================================================
// TESTS XOR GATE
// ============================================================================

Test(xor_gate, true_xor_false_equals_true) {
    nts::Input inputA, inputB;
    nts::Xor xorGate;
    nts::Output output;
    
    inputA.setValue(nts::True);
    inputB.setValue(nts::False);
    xorGate.setLink(1, inputA, 1);
    xorGate.setLink(2, inputB, 1);
    output.setLink(1, xorGate, 3);
    
    cr_assert_eq(output.compute(1), nts::True);
}

Test(xor_gate, true_xor_true_equals_false) {
    nts::Input inputA, inputB;
    nts::Xor xorGate;
    nts::Output output;
    
    inputA.setValue(nts::True);
    inputB.setValue(nts::True);
    xorGate.setLink(1, inputA, 1);
    xorGate.setLink(2, inputB, 1);
    output.setLink(1, xorGate, 3);
    
    cr_assert_eq(output.compute(1), nts::False);
}

// ============================================================================
// TESTS NOT GATE
// ============================================================================

Test(not_gate, not_true_equals_false) {
    nts::Input input;
    nts::Not notGate;
    nts::Output output;
    
    input.setValue(nts::True);
    notGate.setLink(1, input, 1);
    output.setLink(1, notGate, 2);
    
    cr_assert_eq(output.compute(1), nts::False);
}

Test(not_gate, not_false_equals_true) {
    nts::Input input;
    nts::Not notGate;
    nts::Output output;
    
    input.setValue(nts::False);
    notGate.setLink(1, input, 1);
    output.setLink(1, notGate, 2);
    
    cr_assert_eq(output.compute(1), nts::True);
}

// ============================================================================
// TESTS FACTORY
// ============================================================================

Test(factory, can_create_input) {
    auto comp = nts::Factory::createComponent("input");
    cr_assert_not_null(comp.get());
}

Test(factory, can_create_and) {
    auto comp = nts::Factory::createComponent("and");
    cr_assert_not_null(comp.get());
}

Test(factory, throws_on_unknown_type) {
    cr_assert_throw(nts::Factory::createComponent("unknown"), std::runtime_error);
}

// ============================================================================
// TESTS CIRCUIT
// ============================================================================

Test(circuit, can_add_components) {
    nts::Circuit circuit;
    circuit.addComponent("a", nts::Factory::createComponent("input"));
    circuit.addComponent("b", nts::Factory::createComponent("output"));
    
    cr_assert_not_null(circuit.getComponent("a"));
    cr_assert_not_null(circuit.getComponent("b"));
}

Test(circuit, can_link_components) {
    nts::Circuit circuit;
    circuit.addComponent("a", nts::Factory::createComponent("input"));
    circuit.addComponent("b", nts::Factory::createComponent("output"));
    
    // Ne devrait pas throw
    circuit.createLink("a", 1, "b", 1);
}

Test(circuit, can_set_input_value) {
    nts::Circuit circuit;
    circuit.addComponent("a", nts::Factory::createComponent("input"));
    
    // Ne devrait pas throw
    circuit.setInputValue("a", nts::True);
}

// ============================================================================
// TESTS PARSER
// ============================================================================

Test(parser, can_parse_simple_file) {
    // Créer un fichier temporaire
    std::ofstream tmpFile("/tmp/test_parser.nts");
    tmpFile << ".chipsets:\n";
    tmpFile << "a input\n";
    tmpFile << "b output\n";
    tmpFile << ".links:\n";
    tmpFile << "a:1 b:1\n";
    tmpFile.close();
    
    nts::Circuit circuit;
    nts::Parser parser(circuit);
    
    // Ne devrait pas throw
    parser.parseFile("/tmp/test_parser.nts");
    
    cr_assert_not_null(circuit.getComponent("a"));
    cr_assert_not_null(circuit.getComponent("b"));
}

Test(parser, throws_on_missing_file) {
    nts::Circuit circuit;
    nts::Parser parser(circuit);
    
    cr_assert_throw(parser.parseFile("nonexistent.nts"), std::runtime_error);
}

Test(parser, ignores_comments) {
    std::ofstream tmpFile("/tmp/test_comments.nts");
    tmpFile << "# This is a comment\n";
    tmpFile << ".chipsets:\n";
    tmpFile << "# Another comment\n";
    tmpFile << "a input\n";
    tmpFile << ".links:\n";
    tmpFile.close();
    
    nts::Circuit circuit;
    nts::Parser parser(circuit);
    
    parser.parseFile("/tmp/test_comments.nts");
    cr_assert_not_null(circuit.getComponent("a"));
}