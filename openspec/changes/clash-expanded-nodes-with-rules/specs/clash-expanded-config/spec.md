# Spec Delta

## Purpose

让 Clash/Mihomo 完整配置同时包含服务端展开的订阅节点、策略组与规则，避免客户端收到 Provider 引用而未在订阅响应中显示实际节点。

## ADDED Requirements

### Requirement: 展开订阅节点的 Clash 完整配置
`/sub` MUST 支持 `expand_nodes=true`，将 HTTP(S) 订阅来源在服务端获取并解析为实际 `proxies` 节点，同时按所选完整配置生成 `proxy-groups` 与 `rules`。该模式 MUST 不生成 `proxy-providers`，且 MUST 不等同于 `list=true`。

#### Scenario: 合并多来源并生成完整配置
- **GIVEN** 目标为 Clash/Mihomo，输入一个或多个 HTTP(S) 订阅来源，并选择 `expand_nodes=true`
- **WHEN** 请求 `/sub` 完成转换
- **THEN** 响应包含各来源解析出的 `proxies`、所选模板生成的策略组与规则，不包含 `proxy-providers`

#### Scenario: 应用远程完整配置模板
- **GIVEN** 用户请求 `expand_nodes=true` 并提供有效的 `config` URL
- **WHEN** 服务生成 Clash 配置
- **THEN** 服务按该模板生成策略组和规则，并将已展开节点用于策略组匹配

### Requirement: 展开配置参数边界
`expand_nodes=true` MUST 仅适用于 `target=clash` 的完整配置请求，并 MUST 与 `list=true` 互斥；不符合条件的组合 MUST 返回明确的 HTTP 400 错误。

#### Scenario: 与纯节点列表模式互斥
- **WHEN** 请求同时包含 `expand_nodes=true` 和 `list=true`
- **THEN** `/sub` 返回 HTTP 400 并说明两种输出模式互斥

#### Scenario: 其他目标使用展开参数
- **WHEN** 请求包含 `expand_nodes=true` 且目标不是 `clash`
- **THEN** `/sub` 返回 HTTP 400 并指出此参数仅适用于 Clash/Mihomo 完整配置

### Requirement: 保持既有输出模式兼容
未请求 `expand_nodes=true` 时，现有 `list=true` 纯节点列表、自动多来源列表及默认 Provider 完整配置 MUST 保持原有行为。

#### Scenario: 纯节点列表仍仅输出节点
- **WHEN** 请求使用 `target=clash&list=true` 且未设置 `expand_nodes=true`
- **THEN** 响应输出 `proxies` 列表，不附加策略组和规则

#### Scenario: 默认 Provider 完整配置不变
- **WHEN** 请求使用 `target=clash` 的普通 HTTP(S) 订阅且未设置 `expand_nodes=true`
- **THEN** 服务继续按原默认策略输出 Provider 完整配置

### Requirement: 控制台生成展开节点配置链接
Clash/Mihomo 控制台在用户选择完整配置模式时 MUST 添加 `expand_nodes=true`，不得添加 `list=true`，并应保留用户选择的 `config` 配置模板。

#### Scenario: 完整配置模式生成链接
- **WHEN** 用户选择 Clash/Mihomo 完整配置模式并提交一个或多个来源
- **THEN** 控制台生成的链接包含 `expand_nodes=true`、不包含 `list=true`，且包含选中的 `config`（若为服务器默认配置则省略）

#### Scenario: 自动模式保持多来源列表
- **WHEN** 用户在自动模式选择多个来源
- **THEN** 控制台继续生成带 `list=true` 的纯节点列表链接，且不添加 `expand_nodes=true`
