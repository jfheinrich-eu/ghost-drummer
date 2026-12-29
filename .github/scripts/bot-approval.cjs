'use strict'

const required = new Map([
  ['commit-policy.yml', 'validate'],
  ['codeql.yml', 'Analyze C++']
])

function matches(pr, repository, run, number) {
  return pr.number === number && pr.state === 'open' && pr.draft === false &&
    pr.user?.login === 'jfheinrich' && pr.base?.repo?.id === repository.id &&
    pr.base.ref === 'main' && pr.base.sha === run.pull_requests[0].base.sha &&
    pr.head?.repo?.id === repository.id &&
    pr.head.ref === run.head_branch && pr.head.sha === run.head_sha
}

async function successfulAttempt(github, repo, trigger, number, [file, name]) {
  const actions = github.rest.actions
  const {data} = await actions.listWorkflowRuns({
    ...repo, workflow_id: file, event: 'pull_request', head_sha: trigger.head_sha, per_page: 100
  })
  // Do not infer success from a similarly named check or an incomplete history.
  if (data.total_count !== data.workflow_runs.length) return
  const runs = data.workflow_runs.filter(run =>
    run.path === '.github/workflows/' + file && run.head_sha === trigger.head_sha &&
    run.head_repository?.id === trigger.repository.id && run.head_branch === trigger.head_branch &&
    (!run.pull_requests?.length || run.pull_requests.some(pr => pr.number === number))
  ).sort((a, b) => b.id - a.id)
  // Retries keep their original run ID. Require the newest run and every
  // attempt that did not conclusively finish before it started.
  const start = Date.parse(runs[0]?.run_started_at)
  if (!Number.isFinite(start)) return
  const attempts = []
  for (const run of runs) {
    const started = Date.parse(run.run_started_at)
    const updated = Date.parse(run.updated_at)
    if (run.status !== 'completed' || !Number.isSafeInteger(run.id) || run.id < 1 ||
        !Number.isFinite(started) || !Number.isFinite(updated) || updated < started) return
    if (updated < start) continue
    const attempt = await verifyAttempt(actions, repo, trigger, number, name, run)
    if (!attempt) return
    attempts.push(attempt)
  }
  return attempts.join('+')
}

async function verifyAttempt(actions, repo, trigger, number, name, current) {
  if (current.conclusion !== 'success' || !Number.isSafeInteger(current.run_attempt) ||
      current.run_attempt < 1) return
  const link = current.pull_requests?.find(pr => pr.number === number)
  if (link?.head?.sha !== trigger.head_sha || link.base?.ref !== 'main' ||
      link.base.sha !== trigger.pull_requests[0].base.sha) return

  const result = await actions.listJobsForWorkflowRunAttempt({
    ...repo, run_id: current.id, attempt_number: current.run_attempt, per_page: 100
  })
  const jobs = result.data.jobs.filter(job => job.name === name)
  if (result.data.total_count !== result.data.jobs.length || jobs.length !== 1 ||
      jobs[0].status !== 'completed' || jobs[0].conclusion !== 'success') return
  return current.id + ':' + current.run_attempt
}

async function eligible(github, context) {
  const {repository, workflow_run: run} = context.payload
  if (run.event !== 'pull_request' || run.conclusion !== 'success' ||
      run.repository?.id !== repository.id || run.head_repository?.id !== repository.id ||
      ![...required.keys()].some(file => run.path === '.github/workflows/' + file) ||
      !run.head_branch || !/^[a-f0-9]{40}$/.test(run.head_sha) ||
      run.pull_requests?.length !== 1) return
  const {number, base, head} = run.pull_requests[0]
  if (!Number.isSafeInteger(number) || number < 1 || head?.sha !== run.head_sha ||
      base?.ref !== 'main' || !/^[a-f0-9]{40}$/.test(base.sha)) return
  const {data} = await github.rest.pulls.get({...context.repo, pull_number: number})
  if (!matches(data, repository, run, number)) return

  // Either workflow can finish last. Its completion triggers a fresh evaluation.
  const attempts = await Promise.all([...required].map(check =>
    successfulAttempt(github, context.repo, run, number, check)))
  if (attempts.every(Boolean)) return {number, attempts: attempts.join(',')}
}

async function approve(github, context, gate, botRequest) {
  const {repository, workflow_run: run} = context.payload
  const bot = 'jfheinrich-bot'
  const actor = await botRequest('/user')
  if (actor.login !== bot) throw new Error('BOT_REVIEW_TOKEN does not belong to the review bot.')

  const {number} = gate
  const target = {...context.repo, pull_number: number}
  const pulls = github.rest.pulls
  const reviews = await github.paginate(pulls.listReviews, {...target, per_page: 100})
  if (reviews.some(review => review.user.login === bot && review.commit_id === run.head_sha &&
      ['APPROVED', 'DISMISSED', 'CHANGES_REQUESTED'].includes(review.state))) return

  const latest = await eligible(github, context)
  if (!latest || latest.number !== number || latest.attempts !== gate.attempts) return
  // The PR may have moved during the job lookups.
  const {data} = await pulls.get(target)
  if (!matches(data, repository, run, number)) return
  await botRequest('/repos/' + target.owner + '/' + target.repo + '/pulls/' + number + '/reviews', {
    commit_id: run.head_sha, event: 'APPROVE',
    body: 'Automated approval after Commit policy and CodeQL passed for this commit.'
  })
}

module.exports = {eligible, approve}
