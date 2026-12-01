# 素材（图与截图）

README 与 `Docs/` 引用的图都在这里。单张已控制在 400 KB 以内，避免拖慢 clone。

| 文件 | 内容 | 来源 | 用在哪 |
|---|---|---|---|
| `oled.jpg` | OLED 实拍：RAW / 电压 / 氧浓度三行读数 | 调试现场拍摄 | README 第一屏 |
| `modbus.png` | Modbus 主站读取 6 个保持寄存器 | 摩尔信使截屏 | README「验证」 |
| `architecture.png` | 四层软件架构 | 设计报告重绘 | README「系统架构」 |
| `tasks.png` | 任务创建顺序 | 设计报告重绘 | `Docs/软件设计-任务流程.md` |
| `flow-sensor.png` | 采集任务流程 | 设计报告重绘 | 同上 |
| `flow-modbus.png` | Modbus 通信任务流程 | 设计报告重绘 | 同上 |
| `flow-oled.png` | 显示任务流程 | 设计报告重绘 | 同上 |
| `dataflow.png` | 队列与共享变量数据流 | 设计报告重绘 | 同上 |

## 再补素材时

- 新增图请控制在 **< 400 KB**（`magick input.png -resize 1400x -strip output.png`），
  动图用 `ffmpeg -i in.mp4 -vf "fps=10,scale=480:-1" -t 8 demo.gif`。
- 照片里不要出现宿舍、工位、门牌、他人正脸；截图里不要带学校/队名、内网 IP、个人路径。
