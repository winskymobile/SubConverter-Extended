# Spec Delta

## Purpose

让原生 `/console/` 页面保留 SubConverter-Extended 的视觉框架与核心订阅转换功能，同时精简顶栏和操作区，移除教程与短链入口。

## ADDED Requirements

### Requirement: 保留控制台视觉框架并精简顶部导航
控制台 MUST 保持现有页面的品牌、颜色和响应式步骤布局；顶部导航 MUST 仅显示主题切换与中英文切换，不显示服务链接或教程入口。

#### Scenario: 查看顶部导航
- **WHEN** 用户打开 `/console/`
- **THEN** 顶栏保留 SubConverter-Extended 品牌、主题切换和语言切换；服务导航链接不出现

### Requirement: 精简品牌和底部区域
控制台 MUST 将顶部品牌链接的显示名称设为“SubConverter-Extended”，并 MUST NOT 显示底部后端说明、配置检查或版本信息。

#### Scenario: 查看品牌与页面底部
- **WHEN** 用户打开 `/console/`
- **THEN** 顶部品牌链接显示“SubConverter-Extended”；底部不显示后端说明或服务页面链接

### Requirement: 提供核心订阅转换输入
控制台 MUST 提供订阅链接、生成类型和远程配置输入，并保留现有高级参数及开关。转换后端 MUST 固定为当前控制台页面的 origin，页面 MUST NOT 显示或接受外部后端地址选择。

#### Scenario: 查看主要输入项
- **WHEN** 用户打开 `/console/`
- **THEN** 页面显示订阅链接、生成类型和远程配置字段；页面没有介绍标题、介绍段落、本地服务说明或外部后端地址选项

#### Scenario: 生成本地服务链接
- **WHEN** 用户填写来源并生成转换链接
- **THEN** 生成链接的 origin 与打开控制台时的 origin 相同，并请求该 origin 下的 `/sub`

#### Scenario: 直接打开站点根路径
- **WHEN** 用户访问站点根路径 `/`
- **THEN** 服务直接返回订阅转换页面；`/console/` 保留为兼容入口

#### Scenario: 选择客户端格式
- **WHEN** 用户展开生成类型选择器
- **THEN** 选项和顺序与 `sub-web-modify` 基线相同：Clash、Sing-Box、Sing-Box-1.15、ShadowRocket、Surge5/6、V2Ray、Trojan、ShadowsocksR、混合订阅（mixed）、Surfboard、Quantumult、Quantumult X、Loon、Mellow、Surge4、Surge3、ClashR、Shadowsocks(SIP002)、Shadowsocks Android(SIP008)、ShadowsocksD 和自动判断客户端

#### Scenario: 选择远程配置
- **WHEN** 用户打开远程配置选择器
- **THEN** 页面按 `sub-web-modify` 基线显示“通用”“ACL规则”“全网搜集规则”“各大机场规则”“特殊”五组共 88 个标签/URL 选项，顺序和值与该基线一致，并支持输入自定义远程配置 URL

### Requirement: 提供上游高级输入与选项
控制台 MUST 在高级功能区域呈现上游的节点过滤、命名、UA、设备、间隔、文件名输入和转换开关，初始值与 `sub-web-modify` 基线一致。

#### Scenario: 查看高级输入
- **WHEN** 用户展开高级功能
- **THEN** 页面显示自定义 UA、包含节点、排除节点、节点命名、远程设备、更新间隔和订阅命名字段

#### Scenario: 使用目标格式下拉框
- **WHEN** 用户查看客户端格式或远程配置下拉框
- **THEN** 下拉箭头与控件右边缘保留明显间距，箭头向内对齐

#### Scenario: 查看高级开关
- **WHEN** 用户打开更多选项
- **THEN** 页面显示“仅输出节点信息”、Emoji、插入默认节点、UDP、XUDP、TFO、基础节点排序、Clash.DoH、私有化 DNS、Surge.DoH、TLS 1.3、展开规则全文、Clash 新字段名、跳过证书验证、过滤不支持节点、插入节点类型和 SingBox-IPV6 开关

#### Scenario: 生成订阅链接
- **WHEN** 用户填写来源并选择生成类型后点击“生成订阅链接”
- **THEN** 页面按上游字段映射生成转换地址，呈现所选后端的完整 URL，并自动复制到剪贴板

### Requirement: 保留核心操作并移除教程与短链
控制台 MUST 提供长链接生成/复制、自定义配置、从 URL 解析和主题切换；MUST NOT 显示教程入口或短链选择、生成及结果控件。

#### Scenario: 查看核心操作
- **WHEN** 用户查看操作区
- **THEN** 页面提供生成订阅链接、自定义配置和从 URL 解析；视频教程与短链入口不出现

#### Scenario: 自定义配置上传
- **WHEN** 用户打开“自定义配置”
- **THEN** 页面显示远程配置上传、JS排序节点、JS筛选节点三个上游标签；对基线中标记暂停的 JS 功能保留其说明与禁用状态

#### Scenario: 从 URL 解析
- **WHEN** 用户输入包含转换查询参数的 URL 并点击解析
- **THEN** 页面回填目标、来源、远程配置、过滤和开关值，后端保持当前控制台 origin，并可继续生成链接

### Requirement: 保持本地数据与服务边界
控制台 MUST 不把来源、过滤条件和生成的订阅链接写入浏览器持久存储；配置上传与 URL 解析请求 MUST 只在用户主动触发相应按钮后发出；页面 MUST NOT 调用短链 API。

#### Scenario: 初次打开页面
- **WHEN** 页面初始化或字段发生变化
- **THEN** 不向配置上传或来源解析 API 发出请求，表单值只保存在当前页面内存

#### Scenario: 生成普通转换链接
- **WHEN** 用户点击“生成订阅链接”
- **THEN** 页面只构造并复制转换 URL，不向来源服务或短链/托管 API 上传订阅来源
