# edge-ai-infer-framework
A multi-threaded edge AI inference framework for RK3568, supporting multi-camera real-time object detection

项目目标：支持多路摄像头同时接入（V4L2）
		零拷贝视频采集（mmap）
		线程池管理异步推理任务
		RKNN模型部署与优化（YOLOv5）
		端到端延迟<100ms@1080P
系统架构：


## 技术栈
- C++17
- Linux V4L2
- POSIX Threads (pthread)
- RKNN Toolkit
- Zero-copy (mmap/dma-buf)

## 开发日志
- [ ] Week 1: 基础线程池 + 无锁环形队列
- [ ] Week 2: V4L2视频采集 + 双缓冲
- [ ] Week 3: RKNN推理接入 + 模型预热
- [ ] Week 4: 多线程流水线整合 + 性能测试

## 硬件环境
- 开发板: RK3568
- OS: Ubuntu 20.04 / Buildroot
- 摄像头: USB UVC / MIPI CSI

## 作者
[茹砚](https://github.com/elainetiny)