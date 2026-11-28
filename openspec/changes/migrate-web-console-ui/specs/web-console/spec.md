# Spec Delta

## Purpose

为 SubConverter-Extended 提供统一、易用的浏览器控制台入口，让用户通过图形界面构造现有订阅转换请求，并继续访问既有诊断、统计与版本页面。

## ADDED Requirements

### Requirement: 控制台入口与导航
系统 MUST 在 `/console/` 提供独立的单页 Web 控制台，在同一页面呈现简要服务总览和订阅链接转换工作流，并链接到现有诊断台与版本页面；统计页面入口 MUST 仅在统计功能启用时展示。

#### Scenario: 打开控制台
- **WHEN** 用户访问 `/console/`
- **THEN** 系统返回控制台页面，用户可在当前页面查看服务说明并完成订阅链接编排，也可导航到 `/inspect` 与 `/version`

#### Scenario: 统计功能未启用
- **GIVEN** 服务未启用统计功能
- **WHEN** 用户打开控制台
- **THEN** 控制台不展示指向 `/dashboard` 的入口

#### Scenario: 统计功能已启用
- **GIVEN** 服务已启用统计功能
- **WHEN** 用户打开控制台
- **THEN** 控制台展示指向现有 `/dashboard` 的入口

### Requirement: 通过控制台构造转换订阅
控制台 MUST 允许用户填写订阅来源并选择现有支持的目标格式，生成指向同一服务 `/sub` 路由的转换订阅地址；控制台 MUST 使用现有 `/sub` 查询参数语义，不得在浏览器中另行实现转换。

#### Scenario: 生成转换订阅地址
- **WHEN** 用户填写有效订阅来源、选择受支持目标并提交
- **THEN** 控制台生成当前服务下的 `/sub` 地址，正确编码 `target` 与 `url`，并将可选转换项映射为 `/sub` 已支持的参数

#### Scenario: 必填字段缺失
- **WHEN** 用户未填写订阅来源或未选择目标并提交
- **THEN** 控制台提示补齐必要输入，且不生成转换订阅地址

#### Scenario: 输出转换订阅
- **GIVEN** 控制台已生成转换订阅地址
- **WHEN** 用户打开或复制该地址
- **THEN** 转换结果由现有 `/sub` 服务按原有行为产生

#### Scenario: 多个来源生成 Clash 节点列表订阅
- **GIVEN** 输出模式为“自动”
- **WHEN** 用户输入多个以 `|` 分隔的非空订阅来源，并选择 Clash/Mihomo 或 ClashR
- **THEN** 控制台生成的 `/sub` 地址包含 `list=true`，使转换输出为可由节点订阅导入的节点列表

#### Scenario: 单一来源保留 Clash 默认输出
- **WHEN** 用户输入单个订阅来源，并选择 Clash/Mihomo 或 ClashR
- **THEN** 控制台生成的 `/sub` 地址不自动包含 `list=true`，保留既有默认输出方式

#### Scenario: 其他目标保留既有输出
- **WHEN** 用户输入多个订阅来源并选择 Clash/Mihomo 与 ClashR 以外的目标格式
- **THEN** 控制台不自动附加 `list=true`，保留所选目标原有输出行为

#### Scenario: 用户选择完整 Clash 配置
- **WHEN** 用户选择“完整配置（含策略组和规则）”并提交一个或多个订阅来源
- **THEN** 控制台生成的 `/sub` 地址不包含 `list=true`，由现有服务返回完整 Clash 配置

#### Scenario: 用户选择纯节点列表
- **WHEN** 用户选择“仅节点列表”并提交多个订阅来源
- **THEN** 控制台生成的 `/sub` 地址包含 `list=true`，不要求用户手工编辑查询参数

#### Scenario: 选择远程规则配置预设
- **GIVEN** 目标为 Clash/Mihomo 且输出为完整配置
- **WHEN** 用户选择远程配置预设并生成地址
- **THEN** 控制台将该预设 URL 编码到现有 `config` 参数，完整配置包含该模板的策略组和规则

#### Scenario: 输入自定义远程配置
- **GIVEN** 目标为 Clash/Mihomo 且输出为完整配置
- **WHEN** 用户选择自定义远程配置并输入有效 URL
- **THEN** 控制台将该 URL 编码到 `config` 参数；未输入 URL 时提示填写且不生成地址

#### Scenario: 使用服务默认规则配置
- **GIVEN** 用户选择服务默认远程配置
- **WHEN** 用户生成完整 Clash 配置地址
- **THEN** 控制台不传 `config` 参数，服务使用当前部署偏好配置的默认规则模板

#### Scenario: 切换节点列表与完整配置
- **WHEN** 用户切换 Clash 输出模式
- **THEN** 控制台清除旧结果，并仅在完整配置模式下启用远程配置选择控件

### Requirement: 保持现有服务行为兼容
新增控制台 MUST 保留现有服务入口、路由、参数语义、输出格式及默认直接部署行为。仅启用可选反向代理配置时，代理 MUST 只将精确根路径 `/` 在内部改写到 `/console/`，并原样转发其他路径。

#### Scenario: 访问既有服务路由
- **WHEN** 客户端通过控制台上线前已支持的路由发起请求
- **THEN** 请求仍由原有处理器按原有参数和配置处理，控制台不改变其响应语义

#### Scenario: 根路径保持既有行为
- **GIVEN** 未启用可选反向代理配置
- **WHEN** 客户端直接访问应用的 `/`
- **THEN** 系统继续执行上线前的根路径和静态文件服务行为，不将其重定向到 `/console/`

#### Scenario: 通过可选反向代理从根路径打开控制台
- **GIVEN** 用户启用了项目提供的可选反向代理配置
- **WHEN** 用户访问服务根路径 `/`
- **THEN** 代理在内部将请求改写到 `/console/`，浏览器地址仍保持为根路径

#### Scenario: 代理模式透传既有路径
- **GIVEN** 用户启用了项目提供的可选反向代理配置
- **WHEN** 客户端访问 `/sub`、`/console/`、`/inspect`、`/version` 或原静态文件路径
- **THEN** 代理原样转发请求路径和查询参数，由现有应用处理其响应

#### Scenario: 控制台与既有静态文件配置并存
- **GIVEN** 服务配置了既有静态文件根目录
- **WHEN** 用户访问 `/console/` 或原静态文件路径
- **THEN** 控制台正常返回，原静态文件路径继续由既有静态文件服务处理

### Requirement: 控制台随现有服务交付
控制台 MUST 由现有 SubConverter-Extended 服务提供，使用者无需单独部署 LaoWang 项目的 Node.js/Express 后端即可访问控制台和执行转换。

#### Scenario: 按既有方式部署
- **WHEN** 用户使用现有发行包或容器启动 SubConverter-Extended
- **THEN** 控制台页面由同一服务提供，转换请求仍交由同一服务的 `/sub` 路由处理
