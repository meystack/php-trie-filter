<?php
/**
 * trie_filter extension test script
 */

echo "=== trie_filter Extension Test ===" . PHP_EOL . PHP_EOL;

if (!extension_loaded('trie_filter')) {
    die("Error: trie_filter extension not loaded." . PHP_EOL);
}
echo "Extension loaded." . PHP_EOL . PHP_EOL;

// ── Test 1: Create and store keywords ──
echo "[Test 1] Create trie and store keywords..." . PHP_EOL;

$trie = trie_filter_new();
if (!$trie) {
    die("Failed to create trie");
}

$words = ['word', 'word1', 'word3', 'a', 'ab', 'abc', 'b', 'spam', 'filter', 'test'];
foreach ($words as $word) {
    $ret = trie_filter_store($trie, $word);
    if (!$ret) {
        echo "  Failed to store: {$word}" . PHP_EOL;
    }
}
echo "  Stored " . count($words) . " keywords." . PHP_EOL;

// ── Test 2: Save to file ──
echo PHP_EOL . "[Test 2] Save trie to file..." . PHP_EOL;

$dictFile = __DIR__ . '/test_dict.tree';
$ret = trie_filter_save($trie, $dictFile);
echo "  Save: " . ($ret ? "OK" : "FAILED") . PHP_EOL;

// ── Test 3: Load from file ──
echo PHP_EOL . "[Test 3] Load trie from file..." . PHP_EOL;

$trie = trie_filter_load($dictFile);
if (!$trie) {
    die("Failed to load trie from file");
}
echo "  Load: OK" . PHP_EOL;

// ── Test 4: Search single ──
echo PHP_EOL . "[Test 4] Search single match..." . PHP_EOL;

$text = 'hello word2 haha word1 word4 word2';
$arrRet = trie_filter_search($trie, $text);
if (!empty($arrRet)) {
    $matched = substr($text, $arrRet[0], $arrRet[1]);
    echo "  Found: offset={$arrRet[0]} length={$arrRet[1]} word='{$matched}'" . PHP_EOL;
} else {
    echo "  No match found." . PHP_EOL;
}

// ── Test 5: Search all ──
echo PHP_EOL . "[Test 5] Search all matches..." . PHP_EOL;

$arrRet = trie_filter_search_all($trie, $text);
foreach ($arrRet as $i => $match) {
    $word = substr($text, $match[0], $match[1]);
    echo "  [{$i}] offset={$match[0]} length={$match[1]} word='{$word}'" . PHP_EOL;
}

// ── Test 6: No match ──
echo PHP_EOL . "[Test 6] No match test..." . PHP_EOL;

$arrRet = trie_filter_search($trie, 'hello world');
echo "  Result: " . (empty($arrRet) ? "No match (expected)" : "Unexpected match!") . PHP_EOL;

// ── Test 7: Spam filter test ──
echo PHP_EOL . "[Test 7] Spam filter test..." . PHP_EOL;

$text = 'this is a spam message with filter and test keywords';
$arrRet = trie_filter_search_all($trie, $text);
if (!empty($arrRet)) {
    foreach ($arrRet as $i => $match) {
        $word = substr($text, $match[0], $match[1]);
        echo "  [{$i}] offset={$match[0]} length={$match[1]} word='{$word}'" . PHP_EOL;
    }
} else {
    echo "  No match found." . PHP_EOL;
}

// ── Test 8: Write and read back ──
echo PHP_EOL . "[Test 8] Write to binary and read back..." . PHP_EOL;

$binData = trie_filter_write($trie);
if ($binData !== false) {
    echo "  Binary size: " . strlen($binData) . " bytes" . PHP_EOL;

    $trie2 = trie_filter_read($binData);
    if ($trie2) {
        $arrRet = trie_filter_search_all($trie2, 'test abc test');
        echo "  Read-back search: " . count($arrRet) . " matches" . PHP_EOL;
        trie_filter_free($trie2);
    } else {
        echo "  Read-back FAILED" . PHP_EOL;
    }
} else {
    echo "  Write FAILED" . PHP_EOL;
}

// ── Test 9: Delete keyword ──
echo PHP_EOL . "[Test 9] Delete keyword test..." . PHP_EOL;

$text = 'test word abc';
$before = trie_filter_search_all($trie, $text);
echo "  Before delete: " . count($before) . " matches" . PHP_EOL;

if (trie_filter_delete($trie, "word")) {
    $after = trie_filter_search_all($trie, $text);
    echo "  After delete 'word': " . count($after) . " matches" . PHP_EOL;
} else {
    echo "  Delete failed" . PHP_EOL;
}

// ── Cleanup ──
trie_filter_free($trie);

if (file_exists($dictFile)) {
    unlink($dictFile);
}

echo PHP_EOL . "=== All tests completed ===" . PHP_EOL;
