// Modified for LumaDock on 2026-12-26. See NOTICE.md.
//! Manual releases only. Never download, remove or execute another build.
use crate::jobs::{Link,Msg};
use smooth_core::release::Release;
pub enum Answer { Newest(Release), Nothing, Silence }
pub fn memory_file() -> std::path::PathBuf { crate::app::file("update.json") }
pub fn clean() {}
pub fn look(link:&Link) { link.send(Msg::Release(Answer::Silence)); }
pub fn fetch(link:&Link,_:Release,_:bool) { link.send(Msg::Updated(Err("Manual releases only".into()))); }
