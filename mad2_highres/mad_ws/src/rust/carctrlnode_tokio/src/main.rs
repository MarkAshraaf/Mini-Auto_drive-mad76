use r2r;
//use r2r::mbmadmsgs::msg::CarOutputsExtList;
use futures::{StreamExt, future};

#[tokio::main]
async fn main() -> Result<(), Box<dyn std::error::Error>> {
    let ctx = r2r::Context::create()?;
    let mut node = r2r::Node::create(ctx, "carctrlnode_r2r", "")?;
    
    let sub = node.subscribe::<r2r::mbmadmsgs::msg::CarOutputsExtList>("/mad/locate/caroutputsext")?;

    let handle = tokio::task::spawn_blocking(move || loop {
        node.spin_once(std::time::Duration::from_millis(100));
    });

    sub.for_each(|msg| {
        println!("s[0] = {}", msg.list[0].s[0]);
        future::ready(())
    }).await;

    handle.await?;
   
    Ok(())
}