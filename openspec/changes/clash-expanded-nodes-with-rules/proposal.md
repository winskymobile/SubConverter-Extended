# Proposal

## Why

当前 Clash 多来源自动模式输出纯 `proxies:` 列表，而完整配置模式对 HTTP(S) 订阅默认输出 `proxy-providers` 引用；两种输出都无法满足“响应中直接列出合并后的节点，同时包含策略组和规则”的使用方式。新增服务端展开模式，让用户能将合并节点作为完整配置导入客户端。

## What Changes

- 为 Clash/Mihomo 完整配置增加服务端展开订阅节点的选项：服务获取并解析各来源，输出实际 `proxies:` 项，并继续应用配置模板的策略组和规则。
- 为 `/sub` 增加独立查询参数区分“完整配置中的服务端节点展开”和现有 `list=true` 纯节点列表语义；两者不得互相替代。
- 在控制台中将“完整配置”细分为默认 Provider 输出与“展开节点的完整配置”；后者继续支持服务器默认规则、预设与自定义远程配置。
- 保持自动多来源纯列表、显式纯列表、默认 Provider 配置及其他目标格式的既有行为不变。
- 明示展开模式会由本服务获取订阅内容，而非交给 Clash/Mihomo 后台刷新 Provider。

## Capabilities

### New Capabilities

- `clash-expanded-config`: 生成包含服务端展开节点、策略组和规则的 Clash/Mihomo 完整配置。

### Modified Capabilities

无。

## Impact

- 影响 `/sub` 查询参数解析、Clash 订阅获取路径与配置生成，以及内置控制台的 Clash 输出模式和说明。
- 不增加服务、依赖或路由；不改变 `list=true`、默认 Provider 模式、非 Clash 目标及现有部署入口。
- 扩展后的输出会在订阅请求时由服务端拉取节点来源，并继续遵守现有安全策略、超时、过滤及资源上限。
