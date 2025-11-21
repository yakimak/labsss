#ifndef STREAM_COMPRESSOR_TESTS_H
#define STREAM_COMPRESSOR_TESTS_H

#include "StreamCompressor.h"
#include "Streams.h"
#include "Sequence.h"
#include <iostream>
#include <cassert>
#include <vector>
#include <memory>

void TestCompressBasic() {
    std::cout << "Testing basic compression..." << std::endl;
    
    std::vector<char> input = {'a', 'a', 'a', 'b', 'b', 'c'};
    StreamCompressor<char> compressor;
    auto compressed = compressor.CompressVector(input);
    
    assert(compressed.size() == 3);
    assert(compressed[0].value == 'a' && compressed[0].count == 3);
    assert(compressed[1].value == 'b' && compressed[1].count == 2);
    assert(compressed[2].value == 'c' && compressed[2].count == 1);
    
    std::cout << "TEST PASSED: TestCompressBasic" << std::endl;
}

void TestDecompressBasic() {
    std::cout << "Testing basic decompression..." << std::endl;
    
    std::vector<CompressedChunk<char>> compressed = {
        CompressedChunk<char>('a', 3),
        CompressedChunk<char>('b', 2),
        CompressedChunk<char>('c', 1)
    };
    
    StreamCompressor<char> compressor;
    auto decompressed = compressor.DecompressVector(compressed);
    
    std::vector<char> expected = {'a', 'a', 'a', 'b', 'b', 'c'};
    assert(decompressed == expected);
    
    std::cout << "TEST PASSED: TestDecompressBasic" << std::endl;
}

void TestCompressDecompressRoundTrip() {
    std::cout << "Testing compress-decompress round trip..." << std::endl;
    
    std::vector<int> original = {1, 1, 1, 2, 2, 3, 3, 3, 3, 4};
    StreamCompressor<int> compressor;
    
    auto compressed = compressor.CompressVector(original);
    auto decompressed = compressor.DecompressVector(compressed);
    
    assert(decompressed == original);
    
    std::cout << "TEST PASSED: TestCompressDecompressRoundTrip" << std::endl;
}

void TestCompressWithStream() {
    std::cout << "Testing compression with stream..." << std::endl;
    
    std::vector<char> input = {'x', 'x', 'y', 'y', 'y', 'z'};
    auto input_seq = std::make_shared<Sequence<char>>(input);
    ReadOnlyStream<char> input_stream(input_seq);
    
    auto output_seq = std::make_shared<Sequence<CompressedChunk<char>>>();
    WriteOnlyStream<CompressedChunk<char>> output_stream(output_seq);
    
    StreamCompressor<char> compressor;
    compressor.CompressStream(input_stream, output_stream);
    
    assert(output_seq->GetLength() == 3);
    assert(output_seq->Get(0).value == 'x' && output_seq->Get(0).count == 2);
    assert(output_seq->Get(1).value == 'y' && output_seq->Get(1).count == 3);
    assert(output_seq->Get(2).value == 'z' && output_seq->Get(2).count == 1);
    
    std::cout << "TEST PASSED: TestCompressWithStream" << std::endl;
}

void TestDecompressWithStream() {
    std::cout << "Testing decompression with stream..." << std::endl;
    
    std::vector<CompressedChunk<int>> compressed = {
        CompressedChunk<int>(5, 2),
        CompressedChunk<int>(7, 3)
    };
    
    auto input_seq = std::make_shared<Sequence<CompressedChunk<int>>>(compressed);
    ReadOnlyStream<CompressedChunk<int>> input_stream(input_seq);
    
    auto output_seq = std::make_shared<Sequence<int>>();
    WriteOnlyStream<int> output_stream(output_seq);
    
    StreamCompressor<int> compressor;
    compressor.DecompressStream(input_stream, output_stream);
    
    std::vector<int> expected = {5, 5, 7, 7, 7};
    assert(output_seq->GetLength() == expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        assert(output_seq->Get((int)i) == expected[i]);
    }
    
    std::cout << "TEST PASSED: TestDecompressWithStream" << std::endl;
}

void TestCompressEmpty() {
    std::cout << "Testing empty input..." << std::endl;
    
    std::vector<char> input;
    StreamCompressor<char> compressor;
    auto compressed = compressor.CompressVector(input);
    
    assert(compressed.empty());
    
    std::cout << "TEST PASSED: TestCompressEmpty" << std::endl;
}

void TestCompressSingleElement() {
    std::cout << "Testing single element..." << std::endl;
    
    std::vector<char> input = {'a'};
    StreamCompressor<char> compressor;
    auto compressed = compressor.CompressVector(input);
    
    assert(compressed.size() == 1);
    assert(compressed[0].value == 'a' && compressed[0].count == 1);
    
    std::cout << "TEST PASSED: TestCompressSingleElement" << std::endl;
}

void TestCompressNoRepeats() {
    std::cout << "Testing input with no repeats..." << std::endl;
    
    std::vector<char> input = {'a', 'b', 'c', 'd'};
    StreamCompressor<char> compressor;
    auto compressed = compressor.CompressVector(input);
    
    assert(compressed.size() == 4);
    for (size_t i = 0; i < compressed.size(); ++i) {
        assert(compressed[i].count == 1);
    }
    
    std::cout << "TEST PASSED: TestCompressNoRepeats" << std::endl;
}

void TestStringCompressor() {
    std::cout << "Testing string compressor..." << std::endl;
    
    StringCompressor compressor;
    std::string original = "aaabbbcc";
    std::string compressed = compressor.CompressStringWithStream(original);
    std::string decompressed = compressor.DecompressString(compressed);
    
    assert(decompressed == original);
    
    std::cout << "TEST PASSED: TestStringCompressor" << std::endl;
}

void TestCompressionRatio() {
    std::cout << "Testing compression ratio calculation..." << std::endl;
    
    StreamCompressor<char> compressor;
    
    // Строка с повторениями должна хорошо сжиматься
    std::vector<char> input(100, 'a'); // 100 символов 'a'
    auto compressed = compressor.CompressVector(input);
    
    double ratio = compressor.GetCompressionRatio(input.size(), compressed.size());
    assert(ratio < 1.0); // Должно быть сжатие
    
    std::cout << "TEST PASSED: TestCompressionRatio" << std::endl;
}

void RunStreamCompressorTests() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "Running Stream Compressor Tests" << std::endl;
    std::cout << "========================================" << std::endl;
    
    TestCompressBasic();
    TestDecompressBasic();
    TestCompressDecompressRoundTrip();
    TestCompressWithStream();
    TestDecompressWithStream();
    TestCompressEmpty();
    TestCompressSingleElement();
    TestCompressNoRepeats();
    TestStringCompressor();
    TestCompressionRatio();
    
    std::cout << "========================================" << std::endl;
    std::cout << "All stream compressor tests passed!" << std::endl;
    std::cout << "========================================" << std::endl;
}

#endif // STREAM_COMPRESSOR_TESTS_H

