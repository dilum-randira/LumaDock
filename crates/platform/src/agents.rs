// Modified for LumaDock on 2026-12-26. See NOTICE.md.
//! Local AI tools are outside the scope of this build.
use std::path::{Path,PathBuf};
pub fn root()->Option<PathBuf>{None}
pub fn stamp(_: &Path)->Option<(u64,std::time::SystemTime)>{None}
pub fn read(_: &Path)->Option<Vec<smooth_core::agents::Row>>{None}
pub fn link(_: &Path,_:&str)->Option<String>{None}
