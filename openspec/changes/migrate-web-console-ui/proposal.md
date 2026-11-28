# Proposal

## Why

SubConverter-Extended 的内置控制台目前只能通过 `/console/` 访问。为自托管用户提供根路径入口可让服务地址更简洁；将入口映射放在可选的部署层反向代理中，可以避免修改核心路由并降低与上游更新的冲突。

## What Changes

- 增加可选的 Caddy 配置和 Docker Compose 覆盖文件，将精确路径 `/` 在代理内部改写到 `/console/`，浏览器地址保持为根路径。
- 反向代理原样转发 `/sub`、`/console/`、`/inspect`、`/version` 等其他路径，保留现有控制台 URL 作为兼容入口。
- 当用户输入多个订阅来源并选择 Clash/Mihomo 或 ClashR 时，控制台自动为转换地址添加 `list=true`，以生成可作为节点订阅导入的列表；单来源及其他目标维持原有行为。
- 保留现有控制台的单页布局和视觉风格，参考 `sub-web-modify` 增加 Clash 完整配置/节点列表模式选择、远程配置预设及自定义配置 URL，并继续通过本服务现有 `/sub` 接口完成转换。
- 不接入参考项目的独立后端选择、短链接服务或自定义配置上传 API；用户订阅来源不写入浏览器存储。
- 不改变 SubConverter-Extended 的 C++ 路由、转换行为或默认直接部署方式；此阶段只修改本地文件，不部署到任何服务器。

## Capabilities

### New Capabilities

- 无

### Modified Capabilities

- `web-console`: 增加可选反向代理提供的根路径控制台入口，同时保留应用自身的现有根路径行为和其他路由。

## Impact

- 新增独立的 Caddy 配置及 Compose 覆盖文件；应用源码和既有默认 Compose 部署保持不变。
- 本地验证覆盖 Compose 配置合并、Caddy 配置校验、根路径入口及其他路径透传；控制台在本地覆盖多来源节点列表、完整 Clash 配置与远程规则选择的参数构造；不执行服务器部署。
