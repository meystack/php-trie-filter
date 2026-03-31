<?php
/**
 * trie_filter 扩展中文测试脚本
 */

echo "=== trie_filter 扩展功能测试（中文） ===\n\n";

// 1. 测试扩展是否加载
if (!extension_loaded('trie_filter')) {
    die("错误: trie_filter 扩展未加载！\n");
}
echo "✓ 扩展已加载\n\n";

// 2. 创建 Trie 树
echo "步骤 1: 创建 Trie 树\n";
$trie = trie_filter_new();
if ($trie === null) {
    die("错误: 无法创建 Trie 树\n");
}
echo "✓ Trie 树创建成功\n\n";

// 3. 加载敏感词
echo "步骤 2: 加载敏感词\n";
$sensitiveWords = file(__DIR__ . '/trie_filter_words.txt', FILE_IGNORE_NEW_LINES | FILE_SKIP_EMPTY_LINES);
echo "从文件读取 " . count($sensitiveWords) . " 个敏感词\n";

$count = 0;
foreach ($sensitiveWords as $word) {
    if (trie_filter_store($trie, $word)) {
        $count++;
    }
}
echo "✓ 成功添加 $count 个敏感词\n\n";

// 4. 保存词库
$dictFile = __DIR__ . '/trie_filter_words.tree';
echo "步骤 3: 保存词库到文件\n";
if (trie_filter_save($trie, $dictFile)) {
    echo "✓ 词库已保存到: $dictFile\n";
    echo "  文件大小: " . filesize($dictFile) . " 字节\n\n";
} else {
    echo "✗ 保存词库失败\n\n";
}

// 5. 测试搜索功能
echo "步骤 4: 测试敏感词搜索\n";

$testTexts = [
    "这是一段正常的文本，不包含敏感词",
    "这个人经常参与赌博活动，还在网上购买毒品",
    "快来加入我们的网络赌博平台，时时彩六合彩应有尽有",
    "暴力催收是违法行为，请大家提高警惕",
    "昨天看到一个关于打击网络诈骗的新闻",
    "这个网站涉嫌传播色情内容和非法集资"
];

foreach ($testTexts as $i => $text) {
    echo "\n测试文本 " . ($i+1) . ": $text\n";

    // 搜索第一个匹配
    $result = trie_filter_search($trie, $text);
    if (!empty($result)) {
        $word = substr($text, $result[0], $result[1]);
        echo "  ✓ 发现敏感词: '$word' (位置: {$result[0]}, 长度: {$result[1]})";
    } else {
        echo "  - 未发现敏感词";
    }

    // 搜索所有匹配
    $allResults = trie_filter_search_all($trie, $text);
    if (!empty($allResults)) {
        echo "\n  - 总共发现 " . count($allResults) . " 个敏感词:";
        foreach ($allResults as $match) {
            $word = substr($text, $match[0], $match[1]);
            echo " '$word'";
        }
    }
    echo "\n";
}

// 6. 测试从文件重新加载
echo "\n步骤 5: 测试从文件加载词库\n";
trie_filter_free($trie);
echo "已释放原 Trie 树\n";

$trie2 = trie_filter_load($dictFile);
if ($trie2 !== null) {
    echo "✓ 从文件成功加载词库\n";

    // 验证加载的词库是否正常工作
    $testText = "测试赌博和色情内容";
    $result = trie_filter_search($trie2, $testText);
    if (!empty($result)) {
        echo "✓ 加载的词库工作正常，检测到敏感词\n";
    } else {
        echo "✗ 加载的词库无法检测敏感词\n";
    }
} else {
    echo "✗ 从文件加载词库失败\n";
}

// 7. 测试二进制读写
echo "\n步骤 6: 测试二进制读写功能\n";
$binaryData = trie_filter_write($trie2);
if ($binaryData !== false) {
    echo "✓ 导出二进制数据成功，长度: " . strlen($binaryData) . " 字节\n";

    $trie3 = trie_filter_read($binaryData);
    if ($trie3 !== null) {
        echo "✓ 从二进制数据加载成功\n";

        $testText = "测试暴力恐怖内容";
        $result = trie_filter_search($trie3, $testText);
        if (!empty($result)) {
            echo "✓ 二进制数据加载的词库工作正常\n";
        }
    } else {
        echo "✗ 从二进制数据加载失败\n";
    }
} else {
    echo "✗ 导出二进制数据失败\n";
}

// 8. 测试删除功能
echo "\n步骤 7: 测试删除敏感词功能\n";
$testText = "测试赌博和色情内容";
echo "删除前搜索 '$testText':\n";
$beforeDelete = trie_filter_search_all($trie2, $testText);
echo "  检测到 " . count($beforeDelete) . " 个敏感词\n";

if (trie_filter_delete($trie2, "赌博")) {
    echo "✓ 删除敏感词 '赌博' 成功\n";
} else {
    echo "✗ 删除敏感词 '赌博' 失败\n";
}

echo "删除后搜索 '$testText':\n";
$afterDelete = trie_filter_search_all($trie2, $testText);
echo "  检测到 " . count($afterDelete) . " 个敏感词\n";

// 清理
trie_filter_free($trie2);
if (isset($trie3)) {
    trie_filter_free($trie3);
}

echo "\n=== 测试完成 ===\n";
